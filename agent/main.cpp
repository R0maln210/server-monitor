#include <fstream>
#include <iostream>
#include <sstream>
#include <string>

double lireMemoire() {
    std::ifstream fichier("/proc/meminfo");
    if (!fichier) {
        std::cerr << "Erreur d'ouverture du fichier\n";
        return -1;
    }
    double total = 0;
    double disponible = 0;
    std::string ligne;

    while (std::getline(fichier, ligne)) {
        std::istringstream flux(ligne);
        std::string nom;
        double valeur;
        flux >> nom >> valeur;

        if (nom == "MemTotal:") {
            total = valeur;
        }
        else if (nom == "MemAvailable:") {
            disponible = valeur;
        }
    }

    double utilisee = total - disponible;
    double calculPourcentage = 100.0 * (utilisee / total);
    return calculPourcentage;
 }

int main() {

    std::cout << lireMemoire() << " \n";
    return 0;
}