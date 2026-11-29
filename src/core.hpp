#pragma once

#include <chrono>
#include <string>
#include <vector>

enum class PetMood {
    Idle,
    Focusing,
    Angry,
    Playing,
};

enum class TimerState {
    Stopped,
    Break,
    Focus,
};

struct Goal {
    std::string id;
    std::string name;
    bool completed = false;
};

struct FocusState {
    std::vector<std::string> banned;
    //std::vector<Goal> goals;

    TimerState timer = TimerState::Stopped;
    int focus_duration = 25 * 60;
    int break_duration = 5 * 60;
    int remaining = 25 * 60;

    PetMood mood = PetMood::Idle;
    int times_angry = 0;
    bool currently_angry = false;

};

class FocusCore {
public:
    void setFocusMinutes(int minutes);
    void setBreakMinutes(int minutes);
    void startFocus();
    void startBreak();
    void stopTimer();
    void tick(int delta_sec);

    //void addGoal(const std::string& id, const std::string& title);
    //void ToggleGoal(const std::string& id);

    void checkWindow(const std::string& window);
    void addBanned(const std::string& keyword);

    bool saveToFile(const std::string& path);
    bool loadFromFile(const std::string& path);

    explicit FocusCore(const FocusState &initial = {});

private:
    static constexpr int min_focus_time = 15;
    static constexpr int max_focus_time = 90;
    static constexpr int min_break_time = 5;
    static constexpr int max_break_time = 20;
    FocusState state;

    static std::string timerToString(const TimerState &timer);
    static std::string moodToString(const PetMood &mood);
    static TimerState stringToTimer(const std::string &s);
    static PetMood stringToMood(const std::string &s);

    void syncMood();
};