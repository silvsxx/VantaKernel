#pragma once
#include "kt/kt.h"

void usermode_init(void);
/* Enter user mode at given entry with given stack. Does not return. */
void usermode_enter(vkt_u64 entry, vkt_u64 user_stack);
