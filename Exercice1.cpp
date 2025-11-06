#include <iostream>
#include <string>
#include <mutex>  

class Configuration {
private:
    std::string cheminFichier;
    std::string utilisateur;
    std::string motDePasse;

    static Configuration* instance;
    static std::mutex mutexInstance;  

    Configuration(std::string chemin = "config.txt", 
                  std::string user = "admin", 
                  std::string pass = "1234")
        : cheminFichier(chemin), utilisateur(user), motDePasse(pass) {}

    Configuration(const Configuration&) = delete;
    Configuration& operator=(const Configuration&) = delete;

public:
    static Configuration* getInstance() {
        if (instance == nullptr) {
            std::lock_guard<std::mutex> lock(mutexInstance);
            if (instance == nullptr)
                instance = new Configuration();
        }
        return instance;
    }

    void afficherParametres() const {
        std::cout << "Chemin : " << cheminFichier << std::endl;
        std::cout << "Utilisateur : " << utilisateur << std::endl;
        std::cout << "Mot de passe : " << motDePasse << std::endl;
    }
};


Configuration* Configuration::instance = nullptr;
std::mutex Configuration::mutexInstance;

int main() {
    Configuration* config = Configuration::getInstance();
    config->afficherParametres();
    return 0;
}
