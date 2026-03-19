#ifndef ITINERARY_LOGIC_H
#define ITINERARY_LOGIC_H

// Core function exposed to the HTTP server
char* process_itinerary_request(const char* json_payload);

// Internal helpers
char* fetch_weather_data(const char* destination);
char* call_llm_api(const char* prompt);
void generate_pdf(const char* json_data, const char* destination);

#endif // ITINERARY_LOGIC_H
