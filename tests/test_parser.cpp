#include "parser.h"
#include <cassert>
#include <cstring>
#include <iostream>
#include <string>

static int tests_failed = 0;

#define CHECK(cond, msg) do { \
    if (!(cond)) { \
        std::cerr << "[FAIL] " << __FILE__ << ":" << __LINE__ << " - " << (msg) << "\n"; \
        ++tests_failed; \
    } \
} while (0)

static Command parse_from_literal(const std::string& text) {
    // parse_command takes a non-const char*, so we make a mutable copy
    std::string copy = text;
    return parse_command(copy.data());
}

static void test_simple_actions() {
    Command c1 = parse_from_literal("look");
    CHECK(c1.action == Action::Look, "'look' should return Action::Look");
    CHECK(std::strcmp(c1.target, "") == 0, "'look' should have an empty target");

    Command c2 = parse_from_literal("quit\n");
    CHECK(c2.action == Action::Quit, "'quit\\n' should return Action::Quit");
    CHECK(std::strcmp(c2.target, "") == 0, "'quit\\n' should have an empty target");

    Command c3 = parse_from_literal("inventory");
    CHECK(c3.action == Action::Inventory, "'inventory' should return Action::Inventory");
}

static void test_actions_with_target() {
    Command c1 = parse_from_literal("move north");
    CHECK(c1.action == Action::Move, "'move north' should return Action::Move");
    CHECK(std::strcmp(c1.target, "north") == 0, "target should be 'north'");

    Command c2 = parse_from_literal("unlock rusty door\n");
    CHECK(c2.action == Action::Unlock, "'unlock rusty door\\n' should return Action::Unlock");
    CHECK(std::strcmp(c2.target, "rusty door") == 0, "target with space should be 'rusty door'");
}

static void test_unknown_and_empty_inputs() {
    Command c1 = parse_from_literal("dance");
    CHECK(c1.action == Action::Unknown, "'dance' should return Action::Unknown");
    CHECK(std::strcmp(c1.target, "") == 0, "'dance' should have an empty target");

    Command c2 = parse_from_literal("");
    CHECK(c2.action == Action::Unknown, "empty string should return Action::Unknown");
    CHECK(std::strcmp(c2.target, "") == 0, "empty string should have an empty target");

    Command c3 = parse_from_literal("   ");
    CHECK(c3.action == Action::Unknown, "whitespace-only input should return Action::Unknown");
}

int main() {
    test_simple_actions();
    test_actions_with_target();
    test_unknown_and_empty_inputs();

    if (tests_failed == 0) {
        std::cout << "[OK] All parser tests passed!\n";
        return 0;
    }

    std::cerr << "[SUMMARY] Failed tests: " << tests_failed << "\n";
    return 1;
}
