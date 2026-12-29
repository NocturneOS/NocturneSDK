//
// Created by ndraey on 22.01.24.
//

#pragma once

#include "stddef.h"
#include "stdint.h"

#ifdef __cplusplus
extern "C" {
#endif

size_t ticks();
void sleep(uint32_t millis);

#ifdef __cplusplus
}
#endif
