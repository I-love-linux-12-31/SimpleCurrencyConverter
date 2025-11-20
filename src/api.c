#include "api.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <curl/curl.h>
#include <libxml/parser.h>
#include <libxml/tree.h>

typedef struct {
    char *data;
    size_t size;
} MemoryStruct;

static size_t write_callback(void *contents, size_t size, size_t nmemb, void *userp) {
    size_t realsize = size * nmemb;
    MemoryStruct *mem = (MemoryStruct *)userp;
    
    char *ptr = realloc(mem->data, mem->size + realsize + 1);
    if (!ptr) {
        printf("Ошибка выделения памяти\n");
        return 0;
    }
    
    mem->data = ptr;
    memcpy(&(mem->data[mem->size]), contents, realsize);
    mem->size += realsize;
    mem->data[mem->size] = 0;
    
    return realsize;
}

static char* get_node_content(xmlNode *node, const char *name) {
    xmlNode *cur = NULL;
    for (cur = node->children; cur; cur = cur->next) {
        if (cur->type == XML_ELEMENT_NODE && 
            strcmp((char*)cur->name, name) == 0) {
            return (char*)xmlNodeGetContent(cur);
        }
    }
    return NULL;
}

CurrencyData* fetch_currency_data(struct tm *date) {
    CURL *curl;
    CURLcode res;
    MemoryStruct chunk = {0};
    
    chunk.data = malloc(1);
    chunk.size = 0;
    
    curl_global_init(CURL_GLOBAL_DEFAULT);
    curl = curl_easy_init();
    
    if (!curl) {
        free(chunk.data);
        return NULL;
    }
    
    char url[256];
    snprintf(url, sizeof(url), 
             "http://www.cbr.ru/scripts/XML_daily.asp?date_req=%02d/%02d/%04d",
             date->tm_mday, date->tm_mon + 1, date->tm_year + 1900);
    
    curl_easy_setopt(curl, CURLOPT_URL, url);
    curl_easy_setopt(curl, CURLOPT_WRITEFUNCTION, write_callback);
    curl_easy_setopt(curl, CURLOPT_WRITEDATA, (void *)&chunk);
    
    res = curl_easy_perform(curl);
    curl_easy_cleanup(curl);
    
    if (res != CURLE_OK) {
        fprintf(stderr, "Ошибка curl: %s\n", curl_easy_strerror(res));
        free(chunk.data);
        return NULL;
    }
    
    xmlDoc *doc = xmlReadMemory(chunk.data, chunk.size, NULL, NULL, 0);
    free(chunk.data);
    
    if (!doc) {
        fprintf(stderr, "Ошибка парсинга XML\n");
        return NULL;
    }

    xmlNode *root = xmlDocGetRootElement(doc);
    
    int count = 0;
    xmlNode *cur = NULL;
    for (cur = root->children; cur; cur = cur->next) {
        if (cur->type == XML_ELEMENT_NODE && 
            strcmp((char*)cur->name, "Valute") == 0) {
            count++;
        }
    }
    
    CurrencyData *data = malloc(sizeof(CurrencyData));
    data->count = count + 1;
    data->currencies = malloc(sizeof(Currency) * data->count);
    
    strcpy(data->currencies[0].name, "Российский рубль");
    data->currencies[0].nominal = 1.0;
    data->currencies[0].value = 1.0;
    
    int idx = 1;
    for (cur = root->children; cur; cur = cur->next) {
        if (cur->type == XML_ELEMENT_NODE && 
            strcmp((char*)cur->name, "Valute") == 0) {
            
            char *name = get_node_content(cur, "Name");
            char *value_str = get_node_content(cur, "Value");
            char *nominal_str = get_node_content(cur, "Nominal");
            
            if (name && value_str && nominal_str) {
                strncpy(data->currencies[idx].name, name, 127);
                data->currencies[idx].name[127] = '\0';
                
                for (int i = 0; value_str[i]; i++) {
                    if (value_str[i] == ',') value_str[i] = '.';
                }
                data->currencies[idx].value = atof(value_str);
                data->currencies[idx].nominal = atof(nominal_str);
                
                idx++;
            }
            
            if (name) xmlFree(name);
            if (value_str) xmlFree(value_str);
            if (nominal_str) xmlFree(nominal_str);
        }
    }
    
    xmlFreeDoc(doc);
    xmlCleanupParser();
    
    return data;
}

void free_currency_data(CurrencyData *data) {
    if (data) {
        free(data->currencies);
        free(data);
    }
}

Currency* find_currency(CurrencyData *data, const char *name) {
    for (int i = 0; i < data->count; i++) {
        if (strcmp(data->currencies[i].name, name) == 0) {
            return &data->currencies[i];
        }
    }
    return NULL;
}

double convert_currency(CurrencyData *data, const char *from, const char *to, double amount) {
    Currency *from_curr = find_currency(data, from);
    Currency *to_curr = find_currency(data, to);
    
    if (!from_curr || !to_curr) {
        return -1.0;
    }
    
    double rubles = amount * from_curr->value / from_curr->nominal;
    return rubles / (to_curr->value / to_curr->nominal);
}
