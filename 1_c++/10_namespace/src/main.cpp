#include "anonymous_namespace copy.hpp"
#include <cstdio>

namespace Audio {
void play() { printf("Playing audio...\n"); }
} // namespace Audio

namespace Video {
void play() { printf("Playing video...\n"); }
} // namespace Video

int main() {
    Audio::play();
    Video::play();

    // function in an anonymous namespace can be called through a regular function
    call_anonymous_play_through_a_regular_function();
    return 0;
}