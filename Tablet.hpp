#pragma once
#include "Equipo.hpp"

class Tablet : public Equipo{
  private:
    double pulgadas;
    std::string sistemaOperativo;
    bool incluyeLapiz;

  public:

    // Contructor 
    Tablet(const int id, const std::string& nombre, const std::string& marca, const std::string& modelo, const double precio, const double pulgadas, const std::string& sistemaOperativo, const bool incluyeLapiz);

    //Getters
    double getPulgadas() const;
    std::string getSistemaOperativo() const;
    bool getIncluyeLapiz() const;

    //metodos sobrescritos de la clase base Equipo
    std::string getDetalles() const override;
    std::string getTipo() const override;
    int getDiasPrestamo() const override;

};
