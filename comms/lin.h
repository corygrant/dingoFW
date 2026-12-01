#pragma once

#include <cstdint>

void InitLin(void);
void LinSleep(void);
bool LinRxIsActive(void);
extern float fLinFrameOk[];    // Var map: 1 when the frame's last transfer was good
extern float fLinFrameCount[]; // Var map: rolling 0-15 counter, steps each time the frame is sent
