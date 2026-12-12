#pragma once

#include <stdint.h>
#include "Config.h"

// Tipovi poruka
enum MessageType : uint8_t
{
    MSG_REPORT_FAULT = 1,
    MSG_REGISTER_CREW = 2,
    MSG_CLAIM = 3,
    MSG_DONE = 4,
    MSG_GET_STATUS = 5,
    MSG_FAULT_OFFER = 6,
    MSG_FAULT_TAKEN = 7,
    MSG_RESPONSE = 8
};

// Statusi kvarova
enum FaultStatus : uint32_t
{
    FAULT_WAITING = 0,
    FAULT_CLAIMED = 1,
    FAULT_RESOLVED = 2
};

// Kodovi rezultata zahteva
enum ResultCode : uint32_t
{
    RESULT_OK = 0,
    RESULT_FAULT_NOT_FOUND = 1,
    RESULT_CREW_NOT_REGISTERED = 2,
    RESULT_CREW_BUSY = 3,
    RESULT_NOT_OFFERED = 4,
    RESULT_FAULT_NOT_WAITING = 5,
    RESULT_NOT_OWNER = 6,
    RESULT_INVALID_REQUEST = 7,
    RESULT_INTERNAL_ERROR = 8
};

// Logicko zaglavlje poruke
struct MessageHeader
{
    uint8_t type;
    uint32_t payloadLength;
    uint32_t requestId;
};
