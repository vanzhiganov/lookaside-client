#include <iostream>
#include <string>
#include <filesystem>
#include <fstream>       // For file operations
#include <iomanip>       // For output formatting
#include <openssl/sha.h> // For SHA512 functions
#include <curl/curl.h>
#include "include/inicpp.h"

void print_usage() {
    std::cout << "Usage:\n"
              << "  lookaside-client [config] <name> [branch] <filename>\n"
              << "  lookaside-client <name> <filename>\n"
              << "  lookaside-client <name> [branch] <filename>\n";
}

std::string calculateSHA512(const std::string& filePath) {
    SHA512_CTX sha512Context;
    SHA512_Init(&sha512Context);

    std::ifstream file(filePath, std::ios::binary);
    if (!file.is_open()) {
        return ""; // Handle file opening error
    }

    char buffer[8192]; // Buffer for reading file in chunks
    while (file.read(buffer, sizeof(buffer))) {
        SHA512_Update(&sha512Context, buffer, file.gcount());
    }
    SHA512_Update(&sha512Context, buffer, file.gcount()); // Process remaining bytes

    unsigned char hash[SHA512_DIGEST_LENGTH];
    SHA512_Final(hash, &sha512Context);

    std::stringstream ss;
    for (int i = 0; i < SHA512_DIGEST_LENGTH; ++i) {
        ss << std::hex << std::setw(2) << std::setfill('0') << static_cast<int>(hash[i]);
    }
    return ss.str();
}



int main(int argc, char* argv[]) {
    // Проверка количества аргументов
    if (argc < 3) {
        print_usage();
        return 1;
    }

    std::string config_name;
    std::string project_name;
    std::string branch_name;
    std::string filename;

    // Парсинг аргументов (config_name и branch_name — необязательные)
    if (argc == 3) {
        // uploader <name> <filename>
        project_name = argv[1];
        filename = argv[2];
    } else if (argc == 4) {
        // uploader <name> <branch> <filename>
        project_name = argv[1];
        branch_name = argv[2];
        filename = argv[3];
    } else if (argc == 5) {
        // uploader <config> <name> <branch> <filename>
        config_name = argv[1];
        project_name = argv[2];
        branch_name = argv[3];
        filename = argv[4];
    } else {
        print_usage();
        return 1;
    }


    const char* home_dir_cstr = std::getenv("HOME");
    std::string home_config_file = ".config/lookaside/lookaside.ini";

    std::filesystem::path home_directory_path = home_dir_cstr;
    std::filesystem::path file_path = home_directory_path / home_config_file;

    std::cout << file_path << std::endl;
    // std::string config_file = file_path;
    if (std::filesystem::exists(file_path)) {
        std::cout << "File exists!" << std::endl;
    } else {
        std::cout << "Config file does not exist." << std::endl;
        return 1;
    }
    std::string config_file = file_path.u8string(); 

    // Чтение INI-файла
    ini::IniFile ini;
    try {
        // TODO: get virtual environment LOOKASIDE_CONFIG or set ~/.config/lookaside/config.ini
        ini.load(config_file);
    } catch (const std::exception& e) {
        std::cerr << "Failed to load ini file: " << e.what() << std::endl;
        return 1;
    }

    // Определение используемой конфигурации
    std::string section;
    if (!config_name.empty()) {
        section = config_name;
    } else {
        // Читаем default из [main]
        try {
            section = ini["main"]["default"].as<std::string>();
        } catch (...) {
            std::cerr << "No default configuration specified in [main] section\n";
            return 1;
        }
    }

    // Получение endpoint
    std::string endpoint;
    try {
        endpoint = ini[section]["endpoint"].as<std::string>();
    } catch (...) {
        std::cerr << "No endpoint found for section: " << section << std::endl;
        return 1;
    }
    std::cout << endpoint << std::endl;

    // Проверка существования файла
    if (!std::filesystem::exists(filename)) {
        std::cerr << "File not found: " << filename << std::endl;
        return 1;
    }

    // Загрузка файла (псевдокод, используйте свою HTTP-библиотеку)
    std::cout << "Uploading " << filename << " to " << endpoint << std::endl;

    // std::string filePath = argv[1];
    std::string sha512Hash = calculateSHA512(filename);

    if (!sha512Hash.empty()) {
        std::cout << sha512Hash << "  " << filename << std::endl;
    } else {
        std::cerr << "Error calculating SHA512 for: " << filename << std::endl;
    }

    std::uintmax_t size = std::filesystem::file_size(filename);
    std::cout << size << std::endl;

    CURL *curl;
    CURLcode res;
    curl_mime *form = NULL;
    curl_mimepart *field = NULL;


    // Initialize libcurl global environment
    curl_global_init(CURL_GLOBAL_ALL);

    // Get a curl handle
    curl = curl_easy_init();

    if (curl) {
        // Create the multipart form
        form = curl_mime_init(curl);

        // Add the file part
        // const char* c_filename = filename.c_str();
        field = curl_mime_addpart(form);
        curl_mime_name(field, "file");
        curl_mime_filedata(field, filename.c_str());

        // Optionally, add other form fields (e.g., a text field)
        field = curl_mime_addpart(form);
        curl_mime_name(field, "name");
        curl_mime_data(field, project_name.c_str(), CURL_ZERO_TERMINATED);

        field = curl_mime_addpart(form);
        curl_mime_name(field, "branch");
        curl_mime_data(field, branch_name.c_str(), CURL_ZERO_TERMINATED);

        field = curl_mime_addpart(form);
        curl_mime_name(field, "sha512sum");
        curl_mime_data(field, sha512Hash.c_str(), CURL_ZERO_TERMINATED);


        curl_easy_setopt(curl, CURLOPT_POSTFIELDSIZE_LARGE, size);


        // Set the URL for the POST request
        curl_easy_setopt(curl, CURLOPT_URL, endpoint.c_str());
        // Set the multipart form for the request
        curl_easy_setopt(curl, CURLOPT_MIMEPOST, form);
        /* tell it to "upload" to the URL */
        // using this for partial upload
        // curl_easy_setopt(curl, CURLOPT_UPLOAD, 1L);
        /* and give the size of the upload (optional) */
        // curl_easy_setopt(curl, CURLOPT_INFILESIZE_LARGE, (curl_off_t)file_info.st_size);
        curl_easy_setopt(curl, CURLOPT_VERBOSE, 1L);

        /* Include server headers in the output */
        // curl_easy_setopt(curl, CURLOPT_HEADER, 1L);

        curl_easy_setopt(curl, CURLOPT_PROTOCOLS, CURLPROTO_HTTP | CURLPROTO_HTTPS);

        // Perform the request
        res = curl_easy_perform(curl);

        // Check for errors
        if (res != CURLE_OK) {
            std::cerr << "curl_easy_perform() failed: " << curl_easy_strerror(res) << std::endl;
        } else {
            std::cout << "POST request successful." << std::endl;
        }

        // Clean up
        curl_easy_cleanup(curl);
        curl_mime_free(form); // Free the multipart form
    } else {
        std::cerr << "Failed to initialize curl." << std::endl;
    }

    // Clean up libcurl global environment
    curl_global_cleanup();

    // Для демонстрации:
    std::cout << "File uploaded successfully!" << std::endl;

    return 0;
}
