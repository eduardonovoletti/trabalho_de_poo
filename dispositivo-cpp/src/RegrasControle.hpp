#ifndef REGRAS_CONTROLE_HPP
#define REGRAS_CONTROLE_HPP

#include "SensoresEspecificos.hpp"
#include "Bomba.hpp"
#include <vector>
#include <iostream>
#include <memory>

// Interface Base da Estratégia (Strategy)
class RegraControle {
public:
    virtual ~RegraControle() = default;
    // Método que executa a análise lógica com base nos sensores e atua nas bombas
    virtual void avaliar(SensorNivel& nivel, SensorPressao& pressao, SensorVazao& vazao, std::vector<std::shared_ptr<Bomba>>& bombas) = 0;
};

// 1. Regra de Segurança: Nível Crítico Baixo (Bloqueia funcionamento a seco)
class RegraNivelBaixo : public RegraControle {
public:
    void avaliar(SensorNivel& nivel, SensorPressao& pressao, SensorVazao& vazao, std::vector<std::shared_ptr<Bomba>>& bombas) override {
        // Limite da dupla ID 50: 30%
        if (nivel.getValor() < 30.0f) {
            for (auto& bomba : bombas) {
                if (bomba->isLigada()) {
                    bomba->desligar();
                    bomba->setStatus("ALERTA");
                    std::cout << "[REGRA] Alerta: Bombas desligadas por Nível Baixo (< 30%).\n";
                }
            }
        }
    }
};

// 2. Regra de Operação: Nível Alto (Aciona esvaziamento)
class RegraNivelAlto : public RegraControle {
private:
    int indexBombaPrincipal = 0; // Controla qual bomba liga primeiro por padrão
public:
    void setBombaPrincipal(int index) { indexBombaPrincipal = index; }

    void avaliar(SensorNivel& nivel, SensorPressao& pressao, SensorVazao& vazao, std::vector<std::shared_ptr<Bomba>>& bombas) override {
        // Limite da dupla ID 50: 80%
        if (nivel.getValor() > 80.0f) {
            // Liga a bomba que estiver definida como principal/da vez
            if (!bombas[indexBombaPrincipal]->isLigada() && bombas[indexBombaPrincipal]->getStatus() != "FALHA") {
                bombas[indexBombaPrincipal]->ligar();
                std::cout << "[REGRA] Nível Alto (> 80%). Ligando Bomba Principal: " << bombas[indexBombaPrincipal]->getId() << "\n";
            }
            // Se o nível continuar subindo muito mesmo com uma ligada, liga a auxiliar de segurança
            if (nivel.getValor() > 88.0f) {
                int indexAuxiliar = (indexBombaPrincipal == 0) ? 1 : 0;
                if (!bombas[indexAuxiliar]->isLigada() && bombas[indexAuxiliar]->getStatus() != "FALHA") {
                    bombas[indexAuxiliar]->ligar();
                    std::cout << "[REGRA] Nível Crítico Elevado (> 88%). Ligando Bomba Auxiliar: " << bombas[indexAuxiliar]->getId() << "\n";
                }
            }
        }
    }
};

// 3. Regra de Segurança: Pressão Limite Alta
class RegraPressaoAlta : public RegraControle {
public:
    void avaliar(SensorNivel& nivel, SensorPressao& pressao, SensorVazao& vazao, std::vector<std::shared_ptr<Bomba>>& bombas) override {
        // Limite da dupla ID 50: 6.5 bar
        if (pressao.getValor() > 6.5f) {
            for (auto& bomba : bombas) {
                if (bomba->isLigada()) {
                    bomba->desligar();
                    bomba->setStatus("ALERTA");
                    std::cout << "[REGRA] CRÍTICO: Bombas desligadas por Pressão Excessiva (> 6.5 bar).\n";
                }
            }
            pressao.setStatus("ALERTA");
        }
    }
};

// 4. Regra Extra da Dupla: Alternância de Bombas para evitar desgaste
class RegraAlternanciaBombas : public RegraControle {
private:
    bool cicloAnteriorAlto = false;
    int proximaBomba = 0;
public:
    void avaliar(SensorNivel& nivel, SensorPressao& pressao, SensorVazao& vazao, std::vector<std::shared_ptr<Bomba>>& bombas) override {
        // Detecta a borda de subida: quando entra na condição de nível alto
        if (nivel.getValor() > 80.0f) {
            if (!cicloAnteriorAlto) {
                // Alterna a ordem para o próximo ciclo de esvaziamento
                proximaBomba = (proximaBomba == 0) ? 1 : 0;
                std::cout << "[REGRA EXTRA] Alternância ativada. Próxima bomba principal definida para ID: " << bombas[proximaBomba]->getId() << "\n";
                cicloAnteriorAlto = true;
            }
        } else {
            cicloAnteriorAlto = false;
        }
    }
    
    int getProximaBombaIndex() const { return proximaBomba; }
};

#endif