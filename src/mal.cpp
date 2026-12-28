// mal.cpp: the quarantine bay. Code that doesn't work yet waits here.
// It is part of the build, but sits inside #if 0, so none of it is used.
#if 0

#include "raylib.h"

// Out-of-breath sound while sprint is locked.
// Why it's here: the .mp3 it needs was not in the zip.
// To bring it back:
//   1. put the file at assets/sounds/breathing.mp3
//   2. call InitAudioDevice() and LoadSound() once when the game loads
//   3. call this from Player::update() with sprintLocked
void updateBreathing(Sound breath, bool sprintLocked)
{
    if (sprintLocked && !IsSoundPlaying(breath)) PlaySound(breath);
    else if (!sprintLocked && IsSoundPlaying(breath)) StopSound(breath);
}

#endif
