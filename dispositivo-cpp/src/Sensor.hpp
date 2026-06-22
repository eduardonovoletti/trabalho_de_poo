#ifndef SENSOR_HPP
#define SENSOR_HPP

#include <string>

class Sensor {
protected: // Encapsulamento: classes filhas acessam, o mundo externo não
    std::string tag;
    float valor;
    std::string unidade;
    std::string status;

public:
    Sensor(const std::string& t, const std::string& u) 
        : tag(t), valor(0.0f), unidade(u), status("NORMAL") {}
    
    virtual ~Sensor() = default;

    // Método virtual puro -> Torna a classe abstrata e garante Polimorfismo
    virtual void atualizarLeitura(float valorSimulado) = 0;

    // Getters para a montagem do JSON posterior
    std::string getTag() const { return tag; }
    float getValor() const { return valor; }
    std::string getUnidade() const { return unidade; }
    std::string getStatus() const { return status; }
    
    void setStatus(const std::string& novoStatus) { status = novoStatus; }
};

#endif
