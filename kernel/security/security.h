#pragma once
#include "kt/kt.h"

void security_init(void);
void security_enable_nx(void);
void security_enable_smep_smap(void);
vkt_u64 security_canary(void);
void security_check_canary(vkt_u64 canary);
