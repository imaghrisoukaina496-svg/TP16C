#include <iostream>
#include <vector>
#include <algorithm>  // ✅ nécessaire pour std::remove

class Observateur {
public:
    virtual void mettreAJour(float temperature, float humidite, float pression) = 0;
    virtual ~Observateur() = default;
};

class StationMeteo {
private:
    std::vector<Observateur*> observateurs;
    float temperature, humidite, pression;

public:
    void ajouterObservateur(Observateur* obs) {
        observateurs.push_back(obs);
    }

    void retirerObservateur(Observateur* obs) {
        observateurs.erase(
            std::remove(observateurs.begin(), observateurs.end(), obs), // ✅ std::remove
            observateurs.end()
        );
    }

    void notifierObservateurs() {
        for (auto obs : observateurs)
            obs->mettreAJour(temperature, humidite, pression);
    }

    void setMesures(float t, float h, float p) {
        temperature = t;
        humidite = h;
        pression = p;
        notifierObservateurs();
    }
};


class AffichageTemperature : public Observateur {
public:
    void mettreAJour(float temperature, float, float) override {
        std::cout << "Temperature actuelle : " << temperature << " °C" << std::endl;
    }
};

class AffichageHumidite : public Observateur {
public:
    void mettreAJour(float, float humidite, float) override {
        std::cout << "Humidite actuelle : " << humidite << " %" << std::endl;
    }
};

class AffichagePression : public Observateur {
public:
    void mettreAJour(float, float, float pression) override {
        std::cout << "Pression actuelle : " << pression << " hPa" << std::endl;
    }
};

int main() {
    StationMeteo station;

    AffichageTemperature temp;
    AffichageHumidite hum;
    AffichagePression pres;

    station.ajouterObservateur(&temp);
    station.ajouterObservateur(&hum);
    station.ajouterObservateur(&pres);

    std::cout << "=== Mise a jour 1 ===" << std::endl;
    station.setMesures(22.5f, 60.0f, 1013.0f);

    std::cout << "\n=== Mise a jour 2 ===" << std::endl;
    station.setMesures(25.0f, 55.0f, 1010.5f);

    return 0;
}
