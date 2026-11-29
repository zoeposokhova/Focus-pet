#include "core.hpp"
#include "third party/json.hpp"

#include <string>
#include <vector>
#include <cctype>
#include <algorithm>
#include <fstream>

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


void FocusCore::tick(int delta_sec) {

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

bool FocusCore::saveToFile(const std::string& path) {

};

bool FocusCore::loadFromFile(const std::string& path) {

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