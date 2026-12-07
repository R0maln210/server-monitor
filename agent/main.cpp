#include <fstream>
#include <iostream>
#include <sstream>
#include <string>
#include <filesystem>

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

int main() {

    std::cout << "Mémoire : " << lireMemoire() << " %\n";
    std::cout << "Disque : " << lireDisque() << " %\n";
    return 0;
}