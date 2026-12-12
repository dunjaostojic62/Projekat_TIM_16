#pragma once

#include "Models.h"

// Uloge klijenata
enum ClientRole
{
    ROLE_REPORTER = 1,
    ROLE_CREW = 2
};

// Zahtev koji radna nit prosledjuje poslovnoj logici
struct DispatchRequest
{
    uint64_t connectionId;
    ClientRole role;

    MessageType type;
    uint32_t requestId;

    ReportFaultPayload reportFault;
    RegisterCrewPayload registerCrew;
    FaultIdPayload fault;
};

// Funkcije mreznog dela za dodavanje poruka u red slanja
struct DispatchCallbacks
{
    bool (*enqueueResponse)(
        uint64_t connectionId,
        uint32_t requestId,
        MessageType requestType,
        const ResponsePayload& response);

    bool (*enqueueFaultOffer)(
        uint64_t connectionId,
        const FaultOfferPayload& offer);

    bool (*enqueueFaultTaken)(
        uint64_t connectionId,
        const FaultTakenPayload& notification);
};

// Inicijalizacija poslovne logike i struktura podataka
bool DispatchInitialize(const DispatchCallbacks& callbacks);

// Pokretanje vremenske niti TV
bool DispatchStartTimer();

// Obrada pristiglog zahteva
void DispatchProcessRequest(const DispatchRequest& request);

// Obrada prekida veze klijenta
void DispatchOnDisconnect(uint64_t connectionId);

// Zaustavljanje vremenske niti TV
void DispatchStopTimer();

// Oslobadjanje struktura podataka i resursa
void DispatchShutdown();
