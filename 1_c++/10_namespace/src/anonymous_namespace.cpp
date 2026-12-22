#include <cstdio>
#include <string>

// The anonymous namespace is used to restrict the visibility of its contents to this translation unit
// It should not be added into the header file
namespace {
std::string msg = "Hello from the anonymous namespace!";
void anonymous_play() { printf("%s\n", msg.c_str()); }
} // namespace

void call_anonymous_play_through_a_regular_function() { anonymous_play(); }