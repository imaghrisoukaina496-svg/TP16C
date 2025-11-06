#include <iostream>
#include <vector>
#include <string>
#include <algorithm> 
#include <memory>    

class StrategieTri {
public:
    virtual void trier(std::vector<std::string>& data) const = 0;
    virtual ~StrategieTri() = default;
};


class TriCroissant : public StrategieTri {
public:
    void trier(std::vector<std::string>& data) const override {
        std::sort(data.begin(), data.end());
    }
};

class TriDecroissant : public StrategieTri {
public:
    void trier(std::vector<std::string>& data) const override {
        std::sort(data.rbegin(), data.rend());
    }
};

class TriParLongueur : public StrategieTri {
public:
    void trier(std::vector<std::string>& data) const override {
        std::sort(data.begin(), data.end(),
                  [](const std::string& a, const std::string& b) {
                      return a.size() < b.size();
                  });
    }
};

class GestionnaireTri {
private:
    std::unique_ptr<StrategieTri> strategie; 

public:
    void setStrategie(std::unique_ptr<StrategieTri> s) {
        strategie = std::move(s);
    }

    void trier(std::vector<std::string>& data) const {
        if (strategie)
            strategie->trier(data);
        else
            std::cout << "Aucune stratégie definie !" << std::endl;
    }
};

int main() {
    std::vector<std::string> mots = {"banane", "pomme", "kiwi", "fraise", "ananas"};

    GestionnaireTri gestionnaire;

    std::cout << "=== Tri croissant ===" << std::endl;
    gestionnaire.setStrategie(std::make_unique<TriCroissant>());
    gestionnaire.trier(mots);
    for (auto& m : mots) std::cout << m << " ";
    std::cout << "\n\n";

    std::cout << "=== Tri décroissant ===" << std::endl;
    gestionnaire.setStrategie(std::make_unique<TriDecroissant>());
    gestionnaire.trier(mots);
    for (auto& m : mots) std::cout << m << " ";
    std::cout << "\n\n";

    std::cout << "=== Tri par longueur ===" << std::endl;
    gestionnaire.setStrategie(std::make_unique<TriParLongueur>());
    gestionnaire.trier(mots);
    for (auto& m : mots) std::cout << m << " ";
    std::cout << "\n";

    return 0;
}
