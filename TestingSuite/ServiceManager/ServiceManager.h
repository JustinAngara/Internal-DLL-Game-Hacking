#pragma once
// WHAT SERVICES TO PERFORM TESTING ON
#pragma once
#define ANTI_CHEAT (1u << 0) // 0x01
#define CHEAT_ENG  (1u << 1) // 0x02
#define LOADER     (1u << 2) // 0x04

#ifndef CURR_PROJ
#define CURR_PROJ  (CHEAT_ENG | LOADER | ANTI_CHEAT)

// EXAMPLES
//#define CURR_PROJ  (CHEAT_ENG | ANTI_CHEAT)
//#define CURR_PROJ  (CHEAT_ENG )

#endif

// This is going to be a setup for all services and also point to 
// where the testing needs to happen

