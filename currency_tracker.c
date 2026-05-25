#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <time.h>
#include <string.h>
#include <signal.h>
#include <errno.h>
#include <ctype.h>

#define MAX_ENTRIES 256
#define INTERVAL_SECONDS 21600

volatile sig_atomic_t keep_running = 1;

typedef struct {
    char code[16];
    char name[128];
} CurrencyName;

CurrencyName iso_names[] = {
    {"AED", "UAE Dirham"}, {"AFN", "Afghan Afghani"}, {"ALL", "Albanian Lek"},
    {"AMD", "Armenian Dram"}, {"ANG", "Netherlands Antillean Guilder"}, {"AOA", "Angolan Kwanza"},
    {"ARS", "Argentine Peso"}, {"AUD", "Australian Dollar"}, {"AWG", "Aruban Florin"},
    {"AZN", "Azerbaijani Manat"}, {"BAM", "Bosnia-Herzegovina Convertible Mark"}, {"BBD", "Barbadian Dollar"},
    {"BDT", "Bangladeshi Taka"}, {"BGN", "Bulgarian Lev"}, {"BHD", "Bahraini Dinar"},
    {"BIF", "Burundian Franc"}, {"BMD", "Bermudian Dollar"}, {"BND", "Brunei Dollar"},
    {"BOB", "Bolivian Boliviano"}, {"BRL", "Brazilian Real"}, {"BSD", "Bahamian Dollar"},
    {"BTN", "Bhutanese Ngultrum"}, {"BWP", "Botswanan Pula"}, {"BYN", "Belarusian Ruble"},
    {"BZD", "Belize Dollar"}, {"CAD", "Canadian Dollar"}, {"CDF", "Congolese Franc"},
    {"CHF", "Swiss Franc"}, {"CLF", "Chilean Unit of Account (UF)"}, {"CLP", "Chilean Peso"},
    {"CNH", "Chinese Yuan Offshore"}, {"CNY", "Chinese Yuan"}, {"COP", "Colombian Peso"},
    {"CRC", "Costa Rican Colón"}, {"CUP", "Cuban Peso"}, {"CVE", "Cape Verdean Escudo"},
    {"CZK", "Czech Koruna"}, {"DJF", "Djiboutian Franc"}, {"DKK", "Danish Krone"},
    {"DOP", "Dominican Peso"}, {"DZD", "Algerian Dinar"}, {"EGP", "Egyptian Pound"},
    {"ERN", "Eritrean Nakfa"}, {"ETB", "Ethiopian Birr"}, {"EUR", "Euro"},
    {"FJD", "Fijian Dollar"}, {"FKP", "Falkland Islands Pound"}, {"FOK", "Faroese Króna"},
    {"GBP", "British Pound Sterling"}, {"GEL", "Georgian Lari"}, {"GGP", "Guernsey Pound"},
    {"GHS", "Ghanaian Cedi"}, {"GIP", "Gibraltar Pound"}, {"GMD", "Gambian Dalasi"},
    {"GNF", "Guinean Franc"}, {"GTQ", "Guatemalan Quetzal"}, {"GYD", "Guyanaese Dollar"},
    {"HKD", "Hong Kong Dollar"}, {"HNL", "Honduran Lempira"}, {"HRK", "Croatian Kuna"},
    {"HTG", "Haitian Gourde"}, {"HUF", "Hungarian Forint"}, {"IDR", "Indonesian Rupiah"},
    {"ILS", "Israeli New Shekel"}, {"IMP", "Isle of Man Pound"}, {"INR", "Indian Rupee"},
    {"IQD", "Iraqi Dinar"}, {"IRR", "Iranian Rial"}, {"ISK", "Icelandic Króna"},
    {"JEP", "Jersey Pound"}, {"JMD", "Jamaican Dollar"}, {"JOD", "Jordanian Dinar"},
    {"JPY", "Japanese Yen"}, {"KES", "Kenyan Shilling"}, {"KGS", "Kyrgystani Som"},
    {"KHR", "Cambodian Riel"}, {"KID", "Kiribati Dollar"}, {"KMF", "Comorian Franc"},
    {"KRW", "South Korean Won"}, {"KWD", "Kuwaiti Dinar"}, {"KYD", "Cayman Islands Dollar"},
    {"KZT", "Kazakhstani Tenge"}, {"LAK", "Laotian Kip"}, {"LBP", "Lebanese Pound"},
    {"LKR", "Sri Lankan Rupee"}, {"LRD", "Liberian Dollar"}, {"LSL", "Lesotho Loti"},
    {"LYD", "Libyan Dinar"}, {"MAD", "Moroccan Dirham"}, {"MDL", "Moldovan Leu"},
    {"MGA", "Malagasy Ariary"}, {"MKD", "Macedonian Denar"}, {"MMK", "Myanma Kyat"},
    {"MNT", "Mongolian Tugrik"}, {"MOP", "Macanese Pataca"}, {"MRU", "Mauritanian Ouguiya"},
    {"MUR", "Mauritian Rupee"}, {"MVR", "Maldivian Rufiyaa"}, {"MWK", "Malawian Kwacha"},
    {"MXN", "Mexican Peso"}, {"MYR", "Malaysian Ringgit"}, {"MZN", "Mozambican Metical"},
    {"NAD", "Namibian Dollar"}, {"NGN", "Nigerian Naira"}, {"NIO", "Nicaraguan Córdoba"},
    {"NOK", "Norwegian Krone"}, {"NPR", "Nepalese Rupee"}, {"NZD", "New Zealand Dollar"},
    {"OMR", "Omani Rial"}, {"PAB", "Panamanian Balboa"}, {"PEN", "Peruvian Sol"},
    {"PGK", "Papua New Guinean Kina"}, {"PHP", "Philippine Peso"}, {"PKR", "Pakistani Rupee"},
    {"PLN", "Polish Zloty"}, {"PYG", "Paraguayan Guarani"}, {"QAR", "Qatari Rial"},
    {"RON", "Romanian Leu"}, {"RSD", "Serbian Dinar"}, {"RUB", "Russian Ruble"},
    {"RWF", "Rwandan Franc"}, {"SAR", "Saudi Riyal"}, {"SBD", "Solomon Islands Dollar"},
    {"SCR", "Seychellois Rupee"}, {"SDG", "Sudanese Pound"}, {"SEK", "Swedish Krona"},
    {"SGD", "Singapore Dollar"}, {"SHP", "Saint Helena Pound"}, {"SLE", "Sierra Leonean Leone"},
    {"SLL", "Sierra Leonean Leone (old)"}, {"SOS", "Somali Shilling"}, {"SRD", "Surinamese Dollar"},
    {"SSP", "South Sudanese Pound"}, {"STN", "São Tomé and Príncipe Dobra"}, {"SYP", "Syrian Pound"},
    {"SZL", "Swazi Lilangeni"}, {"THB", "Thai Baht"}, {"TJS", "Tajikistani Somoni"},
    {"TMT", "Turkmenistani Manat"}, {"TND", "Tunisian Dinar"}, {"TOP", "Tongan Pa'anga"},
    {"TRY", "Turkish Lira"}, {"TTD", "Trinidad and Tobago Dollar"}, {"TVD", "Tuvaluan Dollar"},
    {"TWD", "Taiwan New Dollar"}, {"TZS", "Tanzanian Shilling"}, {"UAH", "Ukrainian Hryvnia"},
    {"UGX", "Ugandan Shilling"}, {"USD", "United States Dollar"}, {"UYU", "Uruguayan Peso"},
    {"UZS", "Uzbekistani Som"}, {"VES", "Venezuelan Bolívar Soberano"}, {"VND", "Vietnamese Dong"},
    {"VUV", "Vanuatu Vatu"}, {"WST", "Samoan Tala"}, {"XAF", "Central African CFA Franc"},
    {"XCD", "East Caribbean Dollar"}, {"XCG", "Caribbean Guilder"}, {"XDR", "Special Drawing Rights"},
    {"XOF", "West African CFA Franc"}, {"XPF", "CFP Franc"}, {"YER", "Yemeni Rial"},
    {"ZAR", "South African Rand"}, {"ZMW", "Zambian Kwacha"}, {"ZWG", "Zimbabwe Gold"},
    {"ZWL", "Zimbabwean Dollar"}
};

int iso_count = sizeof(iso_names) / sizeof(iso_names[0]);

void handle_signal(int sig) {
    keep_running = 0;
}

const char* get_currency_name(const char* code) {
    for (int i = 0; i < iso_count; i++) {
        if (strcmp(iso_names[i].code, code) == 0) {
            return iso_names[i].name;
        }
    }
    return code;
}

typedef struct {
    char code[16];
    double sum;
    double sum_sq;
    double min_rate;
    double max_rate;
    int count;
    long latest_timestamp;
} RateEntry;

typedef struct {
    char code[16];
    double rate;
    long timestamp;
} SourceRate;

SourceRate all_rates[4096];
int total_rates = 0;

void add_rate(const char* code, double rate, long timestamp) {
    if (total_rates < 4096) {
        strncpy(all_rates[total_rates].code, code, 15);
        all_rates[total_rates].code[15] = '\0';
        all_rates[total_rates].rate = rate;
        all_rates[total_rates].timestamp = timestamp;
        total_rates++;
    }
}

void parse_json_rates(const char* json, long timestamp) {
    const char* rates_start = strstr(json, "\"rates\":{");
    if (!rates_start) {
        const char* usd_start = strstr(json, "\"usd\":{");
        if (usd_start) {
            rates_start = usd_start + 5;
        } else {
            return;
        }
    } else {
        rates_start += 9;
    }

    char buffer[65536];
    strncpy(buffer, rates_start, sizeof(buffer) - 1);
    buffer[sizeof(buffer) - 1] = '\0';

    char *token = strtok(buffer, ",}");
    while (token) {
        char *colon = strchr(token, ':');
        if (colon) {
            *colon = '\0';
            char *key = token;
            while (*key == '"' || *key == ' ' || *key == '\t' || *key == '\n') key++;
            char *key_end = key + strlen(key) - 1;
            while (key_end > key && (*key_end == '"' || *key_end == ' ' || *key_end == '\t' || *key_end == '\n')) {
                *key_end = '\0';
                key_end--;
            }
            
            if (strlen(key) == 3 && isalpha(key[0]) && isalpha(key[1]) && isalpha(key[2])) {
                double rate = atof(colon + 1);
                if (rate > 0 && rate < 100000000) {
                    char upper_code[16];
                    for (int i = 0; i < 3; i++) upper_code[i] = toupper(key[i]);
                    upper_code[3] = '\0';
                    add_rate(upper_code, rate, timestamp);
                }
            }
        }
        token = strtok(NULL, ",}");
    }
}

long fetch_from_url(const char* url, long timestamp) {
    char cmd[2048];
    snprintf(cmd, sizeof(cmd),
        "curl -s --max-time 20 --connect-timeout 10 '%s' 2>/dev/null", url);
    
    FILE *fp = popen(cmd, "r");
    if (!fp) return 0;
    
    char *response = malloc(131072);
    if (!response) {
        pclose(fp);
        return 0;
    }
    response[0] = '\0';
    size_t total = 0;
    char chunk[4096];
    
    while (fgets(chunk, sizeof(chunk), fp) && total < 131000) {
        size_t len = strlen(chunk);
        if (total + len < 131072) {
            strcat(response, chunk);
            total += len;
        }
    }
    pclose(fp);
    
    if (strlen(response) > 10) {
        parse_json_rates(response, timestamp);
    }
    
    free(response);
    return 1;
}

void fetch_all_rates(void) {
    total_rates = 0;
    long now = (long)time(NULL);
    
    fetch_from_url("https://open.er-api.com/v6/latest/USD", now);
    fetch_from_url("https://api.exchangerate-api.com/v4/latest/USD", now);
    fetch_from_url("https://cdn.jsdelivr.net/npm/@fawazahmed0/currency-api@latest/v1/currencies/usd.json", now);
    fetch_from_url("https://api.frankfurter.app/latest?from=USD", now);
    fetch_from_url("https://openrates.io/api/latest?base=USD", now);
}

double median_of_three(double a, double b, double c) {
    if ((a <= b && b <= c) || (c <= b && b <= a)) return b;
    if ((b <= a && a <= c) || (c <= a && a <= b)) return a;
    return c;
}

void aggregate_and_write_csv(const char* filename) {
    RateEntry entries[MAX_ENTRIES];
    int entry_count = 0;
    
    for (int i = 0; i < total_rates; i++) {
        int found = 0;
        for (int j = 0; j < entry_count; j++) {
            if (strcmp(entries[j].code, all_rates[i].code) == 0) {
                double rate = all_rates[i].rate;
                entries[j].sum += rate;
                entries[j].sum_sq += rate * rate;
                entries[j].count++;
                if (rate < entries[j].min_rate) entries[j].min_rate = rate;
                if (rate > entries[j].max_rate) entries[j].max_rate = rate;
                if (all_rates[i].timestamp > entries[j].latest_timestamp) {
                    entries[j].latest_timestamp = all_rates[i].timestamp;
                }
                found = 1;
                break;
            }
        }
        if (!found && entry_count < MAX_ENTRIES) {
            strcpy(entries[entry_count].code, all_rates[i].code);
            entries[entry_count].sum = all_rates[i].rate;
            entries[entry_count].sum_sq = all_rates[i].rate * all_rates[i].rate;
            entries[entry_count].min_rate = all_rates[i].rate;
            entries[entry_count].max_rate = all_rates[i].rate;
            entries[entry_count].count = 1;
            entries[entry_count].latest_timestamp = all_rates[i].timestamp;
            entry_count++;
        }
    }
    
    for (int i = 0; i < entry_count - 1; i++) {
        for (int j = i + 1; j < entry_count; j++) {
            if (strcmp(entries[i].code, entries[j].code) > 0) {
                RateEntry temp = entries[i];
                entries[i] = entries[j];
                entries[j] = temp;
            }
        }
    }
    
    FILE *out = fopen(filename, "w");
    if (!out) return;
    
    char timestamp_str[64];
    time_t now = time(NULL);
    struct tm *tm_info = gmtime(&now);
    strftime(timestamp_str, sizeof(timestamp_str), "%Y-%m-%dT%H:%M:%SZ", tm_info);
    
    fprintf(out, "Currency Code,Currency Name,Rate,Min Rate,Max Rate,Sources,Confidence Score,Last Updated (UTC)\n");
    
    for (int i = 0; i < entry_count; i++) {
        if (entries[i].count < 2) continue;
        
        double mean = entries[i].sum / entries[i].count;
        double variance = (entries[i].sum_sq / entries[i].count) - (mean * mean);
        double stddev = variance > 0 ? sqrt(variance) : 0;
        double cv = mean > 0 ? (stddev / mean) * 100 : 100;
        double confidence = cv < 0.1 ? 100.0 : cv < 0.5 ? 95.0 : cv < 2.0 ? 80.0 : cv < 5.0 ? 60.0 : 30.0;
        if (entries[i].count >= 4) confidence += 5;
        if (confidence > 100) confidence = 100;
        
        double final_rate = mean;
        if (entries[i].count >= 3) {
            double rates_pool[16];
            int pool_count = 0;
            for (int j = 0; j < total_rates; j++) {
                if (strcmp(all_rates[j].code, entries[i].code) == 0 && pool_count < 16) {
                    rates_pool[pool_count++] = all_rates[j].rate;
                }
            }
            for (int a = 0; a < pool_count - 1; a++) {
                for (int b = a + 1; b < pool_count; b++) {
                    if (rates_pool[a] > rates_pool[b]) {
                        double tmp = rates_pool[a];
                        rates_pool[a] = rates_pool[b];
                        rates_pool[b] = tmp;
                    }
                }
            }
            final_rate = rates_pool[pool_count / 2];
        }
        
        char latest_ts[64];
        struct tm *latest_tm = gmtime(&entries[i].latest_timestamp);
        strftime(latest_ts, sizeof(latest_ts), "%Y-%m-%dT%H:%M:%SZ", latest_tm);
        
        fprintf(out, "%s,\"%s\",%.6f,%.6f,%.6f,%d,%.1f%%,%s\n",
            entries[i].code,
            get_currency_name(entries[i].code),
            final_rate,
            entries[i].min_rate,
            entries[i].max_rate,
            entries[i].count,
            confidence,
            latest_ts);
    }
    
    fclose(out);
}

void git_push_update(void) {
    system("gh repo clone ShafinMahmoodCS/currency-tracker /tmp/currency-tracker-clone 2>/dev/null");
    system("cp currency_rates.csv /tmp/currency-tracker-clone/currency_rates.csv 2>/dev/null");
    system("cd /tmp/currency-tracker-clone && git add currency_rates.csv && git commit -m \"Update rates $(date -u +%Y-%m-%dT%H:%M:%SZ)\" && git push origin main 2>/dev/null");
    system("rm -rf /tmp/currency-tracker-clone 2>/dev/null");
}

int main(void) {
    signal(SIGINT, handle_signal);
    signal(SIGTERM, handle_signal);

    printf("Multi-source currency rate tracker started. PID: %d\n", getpid());
    printf("Sources: open.er-api.com, exchangerate-api.com, fawazahmed0, frankfurter.app, openrates.io\n");
    printf("Update interval: %d hours. Output: currency_rates.csv\n", INTERVAL_SECONDS / 3600);
    printf("Using median-of-sources with confidence scoring.\n");
    
    while (keep_running) {
        time_t cycle_start = time(NULL);
        printf("[%ld] Fetching rates from 5 sources...\n", (long)cycle_start);
        fflush(stdout);
        
        fetch_all_rates();
        
        printf("[%ld] Aggregating %d data points...\n", (long)time(NULL), total_rates);
        fflush(stdout);
        
        aggregate_and_write_csv("currency_rates.csv");
        
        printf("[%ld] Rates written to currency_rates.csv\n", (long)time(NULL));
        fflush(stdout);
        
        git_push_update();
        
        printf("[%ld] Pushed to GitHub. Next update in %d hours.\n", (long)time(NULL), INTERVAL_SECONDS / 3600);
        fflush(stdout);
        
        for (int i = 0; i < INTERVAL_SECONDS && keep_running; i++) {
            sleep(1);
        }
    }
    
    printf("\nShutting down currency tracker.\n");
    return 0;
}
