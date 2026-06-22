#ifndef SENSORES_ESPECIFICOS_HPP
#define SENSORES_ESPECIFICOS_HPP

#include "Sensor.hpp"

// 1. Sensor de Nível
class SensorNivel : public Sensor {
public:
    SensorNivel(const std::string& t) : Sensor(t, "%") {}
    
    void atualizarLeitura(float valorSimulado) override {
        this->valor = valorSimulado;
        // Tratamento de limites da dupla ID 50
        if (this->valor < 30.0f || this->valor > 80.0f) {
            this->status = "ALERTA";
        } else {
            this->status = "NORMAL";
        }
    }
};

// 2. Sensor de Pressão
class SensorPressao : public Sensor {
public:
    SensorPressao(const std::string& t) : Sensor(t, "bar") {}
    
    void atualizarLeitura(float valorSimulado) override {
        this->valor = valorSimulado;
        // Limite da dupla ID 50: Pressão Alta > 6.5 bar
        if (this->valor > 6.5f) {
            this->status = "ALERTA";
        } else {
            this->status = "NORMAL";
        }
    }
};

// 3. Sensor de Vazão
class SensorVazao : public Sensor {
public:
    SensorVazao(const std::string& t) : Sensor(t, "L/s") {}
    
    void atualizarLeitura(float valorSimulado) override {
        this->valor = valorSimulado;
        this->status = (this->valor < 0.0f) ? "ERRO" : "NORMAL";
    }
};

// 4. Sensor de Temperatura
class SensorTemperatura : public Sensor {
public:
    SensorTemperatura(const std::string& t) : Sensor(t, "C") {}
    
    void atualizarLeitura(float valorSimulado) override {
        this->valor = valorSimulado;
        this->status = (this->valor > 75.0f) ? "ALERTA" : "NORMAL";
    }
};

#endif
