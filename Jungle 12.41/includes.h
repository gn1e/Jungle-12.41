#pragma once

// In this file, we include everything, so we only need to include one thing in every file.

#include <windows.h>
#include <thread>
#include <iostream>
#include <string>
#include <fstream>
#include <mutex>
#include <vector>
#include <map>
#include <algorithm>
#include <random>
#include <unordered_set>
#include <cstdlib>
#include <ctime>   


#include "Dependencies/MinHook.h"
#include "SDK/SDK.hpp"

#include "Utilities/logger.h"
#include "Utilities/hooks.h"
#include "Utilities/misc.h"

#include "Game/GameMode/GameMode.h"
#include "Game/Player/Controller.h"
#include "Game/Abilities/Abilities.h"
#include "Game/Inventory/Inventory.h"
#include "Game/ABuildingSMActor/Looting.h"