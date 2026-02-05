#include <cstdlib>

enum class GameState : int {
    STATE_INITIALISING = 1,
    STATE_RUNNING_RENDERING,
    STATE_RUNNING_PAUSED,
    STATE_COMPUTING,
    STATE_OTHER,
    STATE_UNKNOWN,
};
