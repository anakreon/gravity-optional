#include "state.h"
#include "world.h"
#include <iostream>

static int tests_failed = 0;

#define CHECK(cond, msg) do { \
    if (!(cond)) { \
        std::cerr << "[FAIL] " << __FILE__ << ":" << __LINE__ << " - " << (msg) << "\n"; \
        ++tests_failed; \
    } \
} while (0)

static void test_initial_state() {
    state_init();
    GameState* state = state_get_state();

    CHECK(state != nullptr, "state_get_state() should not return nullptr");
    CHECK(state->current_room_id == ROOM_ONE, "initial room should be ROOM_ONE");
    CHECK(state->world_state.heavy_door_unlocked == false, "heavy door should initially be locked");
}

static void test_state_mutation_and_reinit() {
    state_init();
    GameState* state = state_get_state();

    state->world_state.heavy_door_unlocked = true;
    CHECK(state_get_state()->world_state.heavy_door_unlocked == true, "heavy door state should update");

    state_init();
    CHECK(state_get_state()->current_room_id == ROOM_ONE, "reinit should restore ROOM_ONE");
    CHECK(state_get_state()->world_state.heavy_door_unlocked == false, "reinit should lock heavy door again");
}

int main() {
    test_initial_state();
    test_state_mutation_and_reinit();

    if (tests_failed == 0) {
        std::cout << "[OK] All state tests passed!\n";
        return 0;
    }

    std::cerr << "[SUMMARY] Failed tests: " << tests_failed << "\n";
    return 1;
}
