#ifndef BOMBA_HPP
#define BOMBA_HPP

#include <string>

class Bomba {
private:
    std::string id;
    bool ligada;
    float vazaoAtual;
    std::string status; // NORMAL, ALERTA, FALHA

public:
    Bomba(const std::string& identificador) 
        : id(identificador), ligada(false), vazaoAtual(0.0f), status("NORMAL") {}

    void ligar() {
        if (status != "FALHA") {
            ligada = true;
            vazaoAtual = 15.5f; // Vazão nominal simulada
        }
    }

    void desligar() {
        ligada = false;
        vazaoAtual = 0.0f;
    }

    // Getters e Setters para controle e simulação de falhas
    std::string getId() const { return id; }
    bool isLigada() const { return ligada; }
    float getVazaoAtual() const { return vazaoAtual; }
    std::string getStatus() const { return status; }
    
    void setVazaoAtual(float vazao) { vazaoAtual = vazao; }
    void setStatus(const std::string& novoStatus) { status = novoStatus; }
};

#endif