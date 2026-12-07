#include <fstream>
#include <iostream>
#include <sstream>
#include <string>
#include <filesystem>
#include <thread>
#include <chrono>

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

int main() {

    std::cout << "Mémoire : " << lireMemoire() << " %\n";

    std::cout << "Disque : " << lireDisque() << " %\n";

    std::cout << "Processeur : " << lireProcesseur() << " %\n";
    return 0;
}