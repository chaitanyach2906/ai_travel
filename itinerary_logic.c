#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "itinerary_logic.h"

// Assuming cJSON and libcurl are linked
// #include "cJSON.h"
// #include <curl/curl.h>

// Helper to mock a fixed JSON response for the frontend to render
static char* build_mock_json_response() {
    const char *mock_data = 
    "{"
    "  \"weather\": {"
    "    \"temp\": 18.5,"
    "    \"description\": \"clear sky\","
    "    \"icon\": \"01d\""
    "  },"
    "  \"itinerary\": ["
    "    {"
    "      \"day\": 1,"
    "      \"theme\": \"Spirits of the Forest\","
    "      \"activities\": ["
    "        {\"name\": \"Fushimi Inari-taisha\", \"time\": \"08:00 AM\", \"description\": \"Walk through the thousands of vermilion torii gates. A mystical morning stroll.\", \"lat\": 34.9671, \"lng\": 135.7727},"
    "        {\"name\": \"Kiyomizu-dera\", \"time\": \"02:00 PM\", \"description\": \"Wooden temple offering stunning views over Kyoto.\", \"lat\": 34.9948, \"lng\": 135.7850}"
    "      ]"
    "    }"
    "  ],"
    "  \"places\": ["
    "    {\"name\": \"Fushimi Inari-taisha\", \"lat\": 34.9671, \"lng\": 135.7727, \"description\": \"Mystical gates\", \"day\": 1},"
    "    {\"name\": \"Kiyomizu-dera\", \"lat\": 34.9948, \"lng\": 135.7850, \"description\": \"Wooden temple\", \"day\": 1}"
    "  ]"
    "}";
    
    char *res = malloc(strlen(mock_data) + 1);
    strcpy(res, mock_data);
    return res;
}

// Memory optimization: define a struct to hold curl memory chunks
struct MemoryStruct {
  char *memory;
  size_t size;
};

// Simulated function for Weather API
char* fetch_weather_data(const char* destination) {
    // libcurl get request to api.openweathermap.org/data/2.5/weather?q=...
    printf("[LOG] Fetching weather for %s...\n", destination);
    return strdup("{\"temp\": 22.0, \"description\": \"scattered clouds\"}");
}

// Simulated function for LLM API (OpenAI/Gemini)
char* call_llm_api(const char* prompt) {
    // libcurl POST request to api.openai.com/v1/chat/completions
    // Construct JSON payload with cJSON, attach headers
    printf("[LOG] Calling LLM API with prompt length: %zu chars\n", strlen(prompt));
    return strdup("{\"choices\": [{\"message\": {\"content\": \"[Mock LLM Response with JSON structure]\"}}]}");
}

// Process wrapper
char* process_itinerary_request(const char* json_payload) {
    printf("[LOG] Processing request payload...\n");
    // 1. Parsing Input JSON (mocked)
    /*
    cJSON *root = cJSON_Parse(json_payload);
    cJSON *dest = cJSON_GetObjectItem(root, "destination");
    cJSON *mood = cJSON_GetObjectItem(root, "mood");
    ...
    cJSON_Delete(root);
    */
    
    const char* mock_dest = "Kyoto";
    
    // 2. Fetch Weather Data
    char* weather_res = fetch_weather_data(mock_dest);
    
    // 3. Construct LLM Prompt
    char prompt_buffer[1024];
    snprintf(prompt_buffer, sizeof(prompt_buffer), 
        "Create a magical 3-day itinerary for %s. The mood is relaxed.", mock_dest);
    
    // 4. Call LLM
    char* llm_raw = call_llm_api(prompt_buffer);
    
    // 5. Parse LLM response and integrate weather to form Final JSON
    // (We return a fixed mock for now to ensure the frontend can render it beautifully)
    char* final_json = build_mock_json_response();
    
    // Cleanup
    free(weather_res);
    free(llm_raw);
    
    return final_json;
}

// Simulated PDF Generation
void generate_pdf(const char* json_data, const char* destination) {
    // Using libharu (HPDF)
    /*
    HPDF_Doc  pdf = HPDF_New(error_handler, NULL);
    HPDF_Page page = HPDF_AddPage(pdf);
    ...
    HPDF_SaveToFile(pdf, "Itinerary.pdf");
    HPDF_Free(pdf);
    */
    printf("[LOG] Generating PDF for %s...\n", destination);
}
