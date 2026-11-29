#include "core.hpp"
#include "third party/json.hpp"

#include <string>
#include <vector>
#include <algorithm>
#include <fstream>
#include <stdexcept>

using nlohmann::json;

void FocusCore::setFocusMinutes(const int minutes) {
    const int clamped = std::clamp(minutes, min_focus_time, max_focus_time);
    state.focus_duration = clamped * 60;
    if (state.timer == TimerState::Focus || state.timer == TimerState::Stopped) {
        state.remaining = state.focus_duration;
    }
}

void FocusCore::setBreakMinutes(const int minutes) {
    const int clamped = std::clamp(minutes, min_focus_time, max_focus_time);
    state.focus_duration = clamped * 60;
    if (state.timer == TimerState::Break) {
        state.remaining = state.focus_duration;
    }
}

void FocusCore::startFocus() {
    state.timer = TimerState::Focus;
    if (state.remaining <= 0 || state.remaining > state.focus_duration) {
        state.remaining = state.focus_duration;
    }
    syncMood();
}

void FocusCore::startBreak() {
    state.timer = TimerState::Break;
    state.remaining = state.break_duration;
    syncMood();
}

void FocusCore::stopTimer() {
    state.timer = TimerState::Stopped;
    state.remaining = state.focus_duration;
    syncMood();
}

std::string FocusCore::moodToString(const PetMood &mood) {
    if (mood == PetMood::Focusing) {
        return "focusing";
    }
    else if (mood == PetMood::Angry) {
        return "angry";
    }
    else if (mood == PetMood::Idle) {
        return "idle";
    }
    else if (mood == PetMood::Playing) {
        return "playing";
    }
    return "idle";
}

std::string FocusCore::timerToString(const TimerState &timer) {
    if (timer == TimerState::Focus) {
        return "focus";
    }
    else if (timer == TimerState::Stopped) {
        return "stopped";
    }
    else if (timer == TimerState::Break) {
        return "break";
    }
    return "stopped";
}

TimerState FocusCore::stringToTimer(const std::string &s) {
    if (s == "focus") {
        return TimerState::Focus;
    }
    else if (s == "stopped") {
        return TimerState::Stopped;
    }
    else if (s == "break") {
        return TimerState::Break;
    }
    return TimerState::Stopped;
}

PetMood FocusCore::stringToMood(const std::string &s) {
    if (s == "focusing") {
        return PetMood::Focusing;
    }
    else if (s == "angry") {
        return PetMood::Angry;
    }
    else if (s == "idle") {
        return PetMood::Idle;
    }
    else if (s == "playing") {
        return PetMood::Playing;
    }
}

FocusCore::FocusCore(const FocusState &initial) {
    state = initial;
    syncMood();
}

void FocusCore::tick(const int delta_sec) {
    if (delta_sec <= 0) {
        return;
    }
    if (state.timer == TimerState::Stopped) {
        syncMood();
        return;
    }
    state.remaining -= delta_sec;

    if (state.remaining <= 0) {
        if (state.timer == TimerState::Focus) {
            state.timer = TimerState::Break;
            state.remaining = state.break_duration;
            state.currently_angry = false;
        }
        else if (state.timer == TimerState::Break) {
            state.timer = TimerState::Stopped;
            state.remaining = state.focus_duration;
            state.currently_angry = false;
        }
    }

    syncMood();
}

/*void FocusCore::addGoal(const std::string& id, const std::string& title) {
    state.goals.push_back(Goal{id, title, false});
};*/

void FocusCore::checkWindow(const std::string& window) {
    bool found = false;
    for (const auto& kw : state.banned) {
        if (kw == window) {
            found = true;
            break;
        }
    }

    state.currently_angry = found;
    if (found) {
        ++state.times_angry;
    }
    syncMood();
};

void FocusCore::addBanned(const std::string& keyword) {
    state.banned.push_back(keyword);
};

static json read_json_file(const std::string& path) {
    std::ifstream f(path);
    if (!f.is_open()) {
        throw std::runtime_error("cannot open " + path);
    }
    return json::parse(f);
}

static void write_json_file(const std::string& path, const json& j) {
    const std::string text = j.dump(2) + '\n';

    std::ofstream f(path, std::ios::binary);
    if (!f.is_open()) {
        throw std::runtime_error("cannot open " + path);
    }
    f << text;
    f.close();
    if (f.fail()) {
        throw std::runtime_error("cannot write " + path);
    }
}

bool FocusCore::saveToFile(const std::string& path) {
    try {
        json j;
        j["timer"] = timerToString(state.timer);
        j["mood"] = moodToString(state.mood);
        j["banned"] = state.banned;
        j["focus_duration"] = state.focus_duration;
        j["break_duration"] = state.break_duration;
        j["remaining"] = state.remaining;
        j["times_angry"] = state.times_angry;
        j["currently_angry"] = state.currently_angry;

        write_json_file(path, j);
        return true;
    } catch (const std::exception&) {
        return false;
    }
};

bool FocusCore::loadFromFile(const std::string& path) {
    try {
        const json j = read_json_file(path);
        FocusState f{};
        f.timer = stringToTimer(j.value("timer", std::string{}));
        f.mood = stringToMood(j.value("mood", std::string{}));
        f.focus_duration = j.value("focus_duration", f.focus_duration);
        f.break_duration = j.value("break_duration", f.break_duration);
        f.remaining = j.value("remaining", f.remaining);
        f.times_angry = j.value("times_angry", f.times_angry);
        f.currently_angry = j.value("currently_angry", f.currently_angry);
        f.banned.clear();
        for (const auto& kw : j["banned"]) {
            f.banned.push_back(kw.get<std::string>());
        }
        state = f;
        syncMood();
        return true;
    } catch (const std::exception&) {
        return false;
    }
};

void FocusCore::syncMood() {
    if (state.currently_angry == true) {
        state.mood = PetMood::Angry;
    }
    else if (state.timer == TimerState::Focus) {
        state.mood = PetMood::Focusing;
    }
    else if (state.timer == TimerState::Stopped) {
        state.mood = PetMood::Idle;
    }
    else if (state.timer == TimerState::Break) {
        state.mood = PetMood::Playing;
    }
}