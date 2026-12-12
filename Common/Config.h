#pragma once

// Mrezna konfiguracija
#define SERVER_IP "127.0.0.1"
#define REPORTER_PORT 5000
#define CREW_PORT 5001

// Konfiguracija regiona
#define REGION_COUNT 5

// Prioriteti kvarova
#define MIN_PRIORITY 1
#define MAX_PRIORITY 3

// Vreme do eskalacije u milisekundama
#define ESCALATION_TIME_MS 10000

// Format i ogranicenja poruka
#define HEADER_SIZE 9
#define MAX_DESCRIPTION_LENGTH 256
#define MAX_PAYLOAD_SIZE 272

// Konfiguracija niti
#define WORKER_THREAD_COUNT 4
#define NOTIFICATION_THREAD_COUNT 2

// Kapacitet kruznog bafera zahteva
#define REQUEST_BUFFER_CAPACITY 1024
