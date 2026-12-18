
#include <curl/curl.h>
#include <stdio.h>
#include <stdlib.h>

int main(void) {

    // TODO: make auth file to generate auth token for mal and store in env to be retrieved here
    const char *access_token = getenv("MAL_ACCESS_TOKEN");


    if (access_token == NULL) {
        printf("Access token not foun d!\n");
        return 1;
    }

    char auth_header[2048];

    snprintf(auth_header, sizeof(auth_header),
        "Authorization: Bearer %s", access_token);

    struct curl_slist *headers = NULL;
    headers = curl_slist_append(headers, auth_header);

    if (headers == NULL) {
        printf("Failed to create headers!\n");
        return 1;
    }

    CURL *curl = curl_easy_init();

    if (curl) {
        CURLcode result;

        curl_easy_setopt(curl, CURLOPT_HTTPHEADER, headers);

        curl_easy_setopt(curl, CURLOPT_URL,
            "https://api.myanimelist.net/v2/users/@me?fields=anime_statistics");

        result = curl_easy_perform(curl);

        if (result != CURLE_OK) {
            fprintf(stderr, "Error: %s\n",
                curl_easy_strerror(result));
        }

        long status;
        curl_easy_getinfo(curl, CURLINFO_RESPONSE_CODE, &status);

        printf("\nHTTP Status: %ld\n", status);

        curl_easy_cleanup(curl);
    }

    curl_slist_free_all(headers);

    return 0;
}
