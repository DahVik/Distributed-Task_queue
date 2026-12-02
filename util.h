#pragma once
#include <arpa/inet.h>
#include <cstdint>
#include <cstring>
#include <string>
#include <vector>

void write_u32(std::vector<uint8_t>& buf, uint32_t val);

std::vector<uint8_t> encode_enqueue(uint32_t producer_id, uint8_t task_type, const std::string& payload);