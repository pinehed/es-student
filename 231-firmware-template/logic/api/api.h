#pragma once

#include "stdio-text-protocol/stdio-text-protocol.h" //Тип command_t

void api_handle(const command_t *command);

bool aaa_parse_u32(const char *text, uint32_t *value);