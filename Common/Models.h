#pragma once

#include "Config.h"
#include "Protocol.h"

// Podaci za prijavu kvara
struct ReportFaultPayload
{
    uint32_t region;
    uint32_t priority;
    uint32_t descriptionLength;
    char description[MAX_DESCRIPTION_LENGTH + 1];
};

// Podaci za registraciju ekipe
struct RegisterCrewPayload
{
    uint32_t region;
};

// Podaci za Claim, Done i GetStatus
struct FaultIdPayload
{
    uint32_t faultId;
};

// Ponuda kvara ekipi
struct FaultOfferPayload
{
    uint32_t faultId;
    uint32_t region;
    uint32_t priority;
    uint32_t descriptionLength;
    char description[MAX_DESCRIPTION_LENGTH + 1];
};

// Obavestenje da je kvar preuzet
struct FaultTakenPayload
{
    uint32_t faultId;
    uint32_t crewId;
};

// Odgovor servisa
struct ResponsePayload
{
    ResultCode resultCode;
    uint32_t value;
};
