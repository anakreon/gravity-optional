#include "actions.h"
#include "command.h"
#include "state.h"
#include "world.h"
#include <cstring>
#include <iostream>

static int tests_failed = 0;

#define CHECK(cond, msg) do { \
    if (!(cond)) { \
        std::cerr << "[FAIL] " << __FILE__ << ":" << __LINE__ << " - " << (msg) << "\n"; \
        ++tests_failed; \
    } \
} while (0)

static Command make_command(Action action, const char* target_str) {
    Command cmd{};
    cmd.action = action;
    if (target_str != nullptr) {
        std::strncpy(cmd.target, target_str, sizeof(cmd.target) - 1);
        cmd.target[sizeof(cmd.target) - 1] = '\0';
    }
    return cmd;
}

static void reset_game() {
    state_init();
    world_init();
}

static void test_quit_and_unknown() {
    reset_game();

    CHECK(actions_execute_command(make_command(Action::Quit, "")) == CommandExecResult::EXIT,
          "Quit should return EXIT");
    CHECK(actions_execute_command(make_command(Action::Unknown, "")) == CommandExecResult::UNKNOWN_COMMAND,
          "Unknown should return UNKNOWN_COMMAND");
}

static void test_move_open_and_locked_door() {
    reset_game();
    GameState* state = state_get_state();

    Command move_heavy = make_command(Action::Move, "heavy door");
    CHECK(actions_execute_command(move_heavy) == CommandExecResult::RUN,
          "Moving into locked door should return RUN");
    CHECK(state->current_room_id == ROOM_ONE,
          "Player should stay in ROOM_ONE when heavy door is locked");

    Command move_right = make_command(Action::Move, "door on the right");
    CHECK(actions_execute_command(move_right) == CommandExecResult::RUN,
          "Moving through open door should return RUN");
    CHECK(state->current_room_id == ROOM_TWO,
          "Player should move to ROOM_TWO");

    Command move_invalid = make_command(Action::Move, "nonexistent exit");
    CHECK(actions_execute_command(move_invalid) == CommandExecResult::RUN,
          "Invalid move should return RUN");
    CHECK(state->current_room_id == ROOM_TWO,
          "Player should stay in ROOM_TWO on invalid exit");
}

static void test_unlock_and_move() {
    reset_game();
    GameState* state = state_get_state();

    Command unlock_missing = make_command(Action::Unlock, "missing door");
    CHECK(actions_execute_command(unlock_missing) == CommandExecResult::RUN,
          "Unlocking missing door should return RUN");
    CHECK(state->world_state.heavy_door_unlocked == false,
          "Heavy door should remain locked");

    Command unlock_heavy = make_command(Action::Unlock, "heavy door");
    CHECK(actions_execute_command(unlock_heavy) == CommandExecResult::RUN,
          "Unlocking heavy door should return RUN");
    CHECK(state->world_state.heavy_door_unlocked == true,
          "Heavy door should be unlocked");

    CHECK(actions_execute_command(unlock_heavy) == CommandExecResult::RUN,
          "Unlocking already unlocked door should return RUN");
    CHECK(state->world_state.heavy_door_unlocked == true,
          "Heavy door should remain unlocked");

    Command move_heavy = make_command(Action::Move, "heavy door");
    CHECK(actions_execute_command(move_heavy) == CommandExecResult::RUN,
          "Moving through unlocked heavy door should return RUN");
    CHECK(state->current_room_id == ROOM_THREE,
          "Player should move to ROOM_THREE after unlocking heavy door");
}

int main() {
    test_quit_and_unknown();
    test_move_open_and_locked_door();
    test_unlock_and_move();

    if (tests_failed == 0) {
        std::cout << "[OK] All actions tests passed!\n";
        return 0;
    }

    std::cerr << "[SUMMARY] Failed tests: " << tests_failed << "\n";
    return 1;
}
