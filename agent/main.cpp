#include <fstream>
#include <iostream>
#include <sstream>
#include <string>
#include <filesystem>
#include <thread>
#include <chrono>
#include <ctime>
#include <stdio.h>
#include <curl/curl.h>

double lireMemoire() {
    std::ifstream fichier("/proc/meminfo");
    if (!fichier) {
        std::cerr << "Erreur d'ouverture du fichier\n";
        return -1;
    }
    double memoireTotal = 0;
    double memoireDisponible = 0;
    std::string ligne;

    while (std::getline(fichier, ligne)) {
        std::istringstream flux(ligne);
        std::string nom;
        double valeur;
        flux >> nom >> valeur;

        if (nom == "MemTotal:") {
            memoireTotal = valeur;
        }
        else if (nom == "MemAvailable:") {
            memoireDisponible = valeur;
        }
    }

    double memoireUtilisee = memoireTotal - memoireDisponible;
    double memoireCalculPourcentage = 100.0 * (memoireUtilisee / memoireTotal);
    return memoireCalculPourcentage;
 }

 double lireDisque() {
    std::filesystem::space_info info = std::filesystem::space("/");

    double disqueUtilise = info.capacity - info.available;
    double disqueCalculPourcentage = 100.0 * (disqueUtilise / info.capacity);
    return disqueCalculPourcentage;
 }

 void lireCompteurs(double &compteursTotal, double &compteursInactif) {
    std::ifstream fichier("/proc/stat");
    if (!fichier) {
        std::cerr << "Erreur d'ouverture du fichier\n";
        return;
    }
    std::string ligne;
    std::getline(fichier, ligne);
    std::istringstream flux(ligne);
    std::string cpu;
    double valeur;
    flux >> cpu;

    compteursTotal = 0;
    compteursInactif = 0;
    for (int i = 0; i < 8; i++) {
        flux >> valeur;
        compteursTotal += valeur;
        if (i == 3 or i == 4) {
            compteursInactif += valeur;
        }
    }
 }

 double lireProcesseur() {
    double total1, inactif1;
    lireCompteurs(total1, inactif1);
    
    std::this_thread::sleep_for(std::chrono::seconds(1));
    
    double total2, inactif2;
    lireCompteurs(total2, inactif2);

    double diffTotal = total2 - total1;
    double diffInactif = inactif2 - inactif1;

    double processeurUtilise = diffTotal - diffInactif;
    double processeurCalculPourcentage = 100.0 * (processeurUtilise / diffTotal);
    return processeurCalculPourcentage;
 }

 std::string creeMessage() {
    std::string host = "pc-romain";
    std::time_t timestamp = std::time(nullptr); 
    double cpu = lireProcesseur();
    double memory = lireMemoire();
    double disk = lireDisque();

    std::ostringstream message;

    message << "{\"host\":\"" << host << "\""
            << ",\"timestamp\":" << timestamp
            << ",\"cpu\":" << cpu
            << ",\"memory\":" << memory
            << ",\"disk\":" << disk
            << "}";

    return message.str();
 }

 bool envoyerMessage(const std::string &message) {
    CURL *curl;
    CURLcode resultat = CURLE_FAILED_INIT;

    curl = curl_easy_init();

    if (curl) {
        struct curl_slist *entetes = nullptr;
        entetes = curl_slist_append(entetes, "Content-Type: application/json");
        curl_easy_setopt(curl, CURLOPT_HTTPHEADER, entetes);
        curl_easy_setopt(curl, CURLOPT_URL, "127.0.0.1:5000/api/metrics");
        curl_easy_setopt(curl, CURLOPT_POSTFIELDS, message.c_str());

        resultat = curl_easy_perform(curl);

        if (resultat != CURLE_OK) {
            std::cerr << "Échec de l'envoi : " << curl_easy_strerror(resultat) << "\n";
        }
        curl_slist_free_all(entetes);
        curl_easy_cleanup(curl);
    }
    return resultat == CURLE_OK;
 }

int main() {


    while (true) {
        envoyerMessage(creeMessage());
        std::this_thread::sleep_for(std::chrono::seconds(4));
    }
    return 0;
}