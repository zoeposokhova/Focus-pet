#include "core.hpp"

#include <cassert>
#include <cstdio>
#include <iostream>
#include <string>

static void test_focus_break_loop_and_end_session() {
    FocusState initial{};
    initial.focus_duration = 10;
    initial.break_duration = 5;
    initial.remaining = 10;

    FocusCore core(initial);
    assert(core.timer() == TimerState::Stopped);
    assert(core.mood() == PetMood::Idle);

    core.startFocus();
    assert(core.timer() == TimerState::Focus);
    assert(core.remaining() == 10);
    assert(core.mood() == PetMood::Focusing);

    core.tick(6);
    assert(core.timer() == TimerState::Focus);
    assert(core.remaining() == 4);

    core.tick(4);
    assert(core.timer() == TimerState::Break);
    assert(core.last_active_timer() == TimerState::Break);
    assert(core.remaining() == 5);
    assert(core.mood() == PetMood::Playing);

    core.tick(5);
    assert(core.timer() == TimerState::Focus);
    assert(core.last_active_timer() == TimerState::Focus);
    assert(core.remaining() == 10);
    assert(core.mood() == PetMood::Focusing);

    core.endSession();
    assert(core.timer() == TimerState::Stopped);
    assert(core.remaining() == 10);
    assert(core.times_angry() == 0);
    assert(!core.currently_angry());
    assert(core.mood() == PetMood::Idle);
}

static void test_pause_and_resume() {
    FocusState initial{};
    initial.focus_duration = 60;
    initial.break_duration = 15;
    initial.remaining = 60;

    FocusCore core(initial);
    core.startFocus();
    core.tick(12);
    assert(core.remaining() == 48);

    core.stopTimer();
    assert(core.timer() == TimerState::Stopped);
    assert(core.last_active_timer() == TimerState::Focus);
    assert(core.remaining() == 48);
    assert(core.mood() == PetMood::Idle);

    core.tick(10);
    assert(core.remaining() == 48);

    core.resumeTimer();
    assert(core.timer() == TimerState::Focus);
    assert(core.remaining() == 48);
    assert(core.mood() == PetMood::Focusing);
}

static void test_distraction_and_anger_tracking() {
    FocusState initial{};
    initial.focus_duration = 30;
    initial.break_duration = 10;
    initial.remaining = 30;

    FocusCore core(initial);
    core.addBanned("YouTube");
    core.addBanned("Discord");

    core.checkWindow("YouTube - Browser");
    assert(!core.currently_angry());
    assert(core.times_angry() == 0);

    core.startFocus();
    core.checkWindow("YouTube - Browser");
    assert(core.currently_angry());
    assert(core.times_angry() == 1);
    assert(core.mood() == PetMood::Angry);

    core.checkWindow("YouTube - Browser");
    assert(core.currently_angry());
    assert(core.times_angry() == 1);

    core.checkWindow("CLion - core.cpp");
    assert(!core.currently_angry());
    assert(core.times_angry() == 1);
    assert(core.mood() == PetMood::Focusing);

    core.checkWindow("Discord | General");
    assert(core.currently_angry());
    assert(core.times_angry() == 2);
    assert(core.mood() == PetMood::Angry);
}

static void test_save_and_load() {
    const std::string path = "test_focus_state.json";

    FocusState initial{};
    initial.focus_duration = 25 * 60;
    initial.break_duration = 5 * 60;
    initial.remaining = 25 * 60;

    FocusCore writer(initial);
    writer.addBanned("reddit");
    writer.startFocus();
    writer.tick(100);
    writer.checkWindow("reddit - feed");
    assert(writer.saveToFile(path));

    FocusCore reader(initial);
    assert(reader.loadFromFile(path));
    assert(reader.timer() == TimerState::Focus);
    assert(reader.remaining() == 25 * 60 - 100);
    assert(reader.times_angry() == 1);
    assert(reader.currently_angry());
    assert(reader.mood() == PetMood::Angry);
    assert(reader.banned().size() == 1);
    assert(reader.banned()[0] == "reddit");

    std::remove(path.c_str());
}

int main() {
    test_focus_break_loop_and_end_session();
    test_pause_and_resume();
    test_distraction_and_anger_tracking();
    test_save_and_load();

    std::cout << "All tests passed.\n";
    return 0;
}