#include "state.h"
#include "texts.h"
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

static const RoomTransition* find_transition(const Room* room, const char* transition_name) {
    if (room == nullptr || transition_name == nullptr) {
        return nullptr;
    }
    for (int i = 0; i < MAX_TRANSITIONS; ++i) {
        if (room->transitions[i].name != nullptr &&
            std::strcmp(room->transitions[i].name, transition_name) == 0) {
            return &room->transitions[i];
        }
    }
    return nullptr;
}

static void test_rooms_initialized() {
    state_init();
    world_init();

    const RoomId ids[] = {ROOM_ONE, ROOM_TWO, ROOM_THREE, ROOM_FOUR};
    for (RoomId id : ids) {
        Room* room = world_get_room(id);
        CHECK(room != nullptr, "world_get_room should return non-null room");
        CHECK(room->name != nullptr && room->name[0] != '\0', "room name should not be empty");
        CHECK(room->description != nullptr && room->description[0] != '\0', "room description should not be empty");
    }
}

static void test_room_transitions_and_heavy_door() {
    state_init();
    world_init();

    Room* room_one = world_get_room(ROOM_ONE);
    const RoomTransition* right_door = find_transition(room_one, "door on the right");
    CHECK(right_door != nullptr, "ROOM_ONE should have 'door on the right'");
    CHECK(right_door->to == ROOM_TWO, "'door on the right' should lead to ROOM_TWO");
    CHECK(right_door->enabled != nullptr && *right_door->enabled == true, "'door on the right' should be enabled");

    const RoomTransition* heavy_door = find_transition(room_one, "heavy door");
    CHECK(heavy_door != nullptr, "ROOM_ONE should have 'heavy door'");
    CHECK(heavy_door->to == ROOM_THREE, "'heavy door' should lead to ROOM_THREE");
    CHECK(heavy_door->enabled != nullptr && *heavy_door->enabled == false, "'heavy door' should start locked");

    GameState* state = state_get_state();
    state->world_state.heavy_door_unlocked = true;
    CHECK(*heavy_door->enabled == true, "'heavy door' should become enabled when unlocked in GameState");

    Room* room_four = world_get_room(ROOM_FOUR);
    const RoomTransition* passage = find_transition(room_four, "hidden passage");
    CHECK(passage != nullptr, "ROOM_FOUR should have 'hidden passage'");
    CHECK(passage->to == ROOM_THREE, "'hidden passage' should lead to ROOM_THREE");
}

int main() {
    test_rooms_initialized();
    test_room_transitions_and_heavy_door();

    if (tests_failed == 0) {
        std::cout << "[OK] All world tests passed!\n";
        return 0;
    }

    std::cerr << "[SUMMARY] Failed tests: " << tests_failed << "\n";
    return 1;
}
