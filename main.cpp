#include <iostream>
#include <vector>
#include <string>
#include <iomanip>

using namespace std;

// ==========================================
// 1. Definição das Classes (Header simulado)
// ==========================================

// Classe Veiculo: Representa o carro do cliente
class Veiculo {
private:
    string placa;
    string modelo;
    int ano;

public:
    Veiculo(string p, string m, int a) : placa(p), modelo(m), ano(a) {}

    // Getters
    string getPlaca() const { return placa; }
    string getModelo() const { return modelo; }
    int getAno() const { return ano; }
    
    // Método para exibir dados formatados
    string getDetalhes() const {
        return "Veiculo: " + modelo + " (" + to_string(ano) + ") - Placa: " + placa;
    }
};

// Classe Mecanico: Profissional responsável
class Mecanico {
private:
    string nome;
    string especialidade;

public:
    Mecanico(string n, string e) : nome(n), especialidade(e) {}

    string getNome() const { return nome; }
    string getEspecialidade() const { return especialidade; }
};

// Classe Peca: Item de estoque
class Peca {
private:
    string nome;
    double valorUnitario;

public:
    Peca(string n, double v) : nome(n), valorUnitario(v) {}

    string getNome() const { return nome; }
    double getValor() const { return valorUnitario; }
};

// Classe Manutencao: Ordem de Serviço (Classe Principal)
class Manutencao {
private:
    static int contadorId; // Para gerar IDs automaticos
    int id;
    string data;
    string descricaoServico;
    Veiculo* veiculo;      // Associação: Manutenção "tem um" veículo
    Mecanico* mecanico;    // Associação: Manutenção "tem um" mecânico
    vector<Peca> listaPecas; // Composição: Lista de peças usadas

public:
    // Construtor
    Manutencao(string d, Veiculo* v, Mecanico* m) 
        : data(d), veiculo(v), mecanico(m) {
        id = ++contadorId;
    }

    // RF-05: Adicionar peças à manutenção
    void adicionarPeca(const Peca& p) {
        listaPecas.push_back(p);
        cout << "[LOG] Peca '" << p.getNome() << "' adicionada a OS #" << id << endl;
    }

    // RF-06: Registrar serviços (descrição)
    void registrarServico(string desc) {
        descricaoServico = desc;
    }

    // RF-07: Calcular custo total (Soma das peças)
    // Nota: Em um sistema real, somaria também o valor da mão de obra
    double calcularTotal() const {
        double total = 0.0;
        for (const auto& peca : listaPecas) {
            total += peca.getValor();
        }
        return total;
    }

    // Método auxiliar para exibir a OS completa (Relatório)
    void exibirOrdemServico() const {
        cout << "\n========================================" << endl;
        cout << "       ORDEM DE SERVICO #" << id << endl;
        cout << "========================================" << endl;
        cout << "Data: " << data << endl;
        cout << veiculo->getDetalhes() << endl;
        cout << "Mecanico Responsavel: " << mecanico->getNome() << " [" << mecanico->getEspecialidade() << "]" << endl;
        cout << "----------------------------------------" << endl;
        cout << "Descricao do Servico:\n" << descricaoServico << endl;
        cout << "----------------------------------------" << endl;
        cout << "Pecas Utilizadas:" << endl;
        
        if (listaPecas.empty()) {
            cout << " - Nenhuma peca registrada." << endl;
        } else {
            for (const auto& p : listaPecas) {
                cout << " - " << left << setw(20) << p.getNome() 
                     << " R$ " << fixed << setprecision(2) << p.getValor() << endl;
            }
        }
        
        cout << "----------------------------------------" << endl;
        cout << "TOTAL A PAGAR: R$ " << calcularTotal() << endl;
        cout << "========================================\n" << endl;
    }

    string getPlacaVeiculo() const {
        return veiculo->getPlaca();
    }
};

// Inicialização do contador estático
int Manutencao::contadorId = 0;

// ==========================================
// 2. Simulação do Sistema (Main)
// ==========================================
int main() {
    cout << ">>> INICIANDO SISTEMA AUTOFIX <<<\n" << endl;

    // 1. Cadastrando recursos básicos (RF-01, RF-02, RF-03)
    // Criando objetos dinamicamente para simular banco de dados em memória
    Veiculo* v1 = new Veiculo("ABC-1234", "Fiat Uno", 2010);
    Veiculo* v2 = new Veiculo("XYZ-9876", "Honda Civic", 2018);

    Mecanico* m1 = new Mecanico("Carlos Silva", "Motor");
    Mecanico* m2 = new Mecanico("Roberto Souza", "Eletrica");

    Peca p1("Oleo 5w30", 45.90);
    Peca p2("Filtro de Oleo", 25.00);
    Peca p3("Pastilha Freio", 120.50);

    // Lista de manutenções (Histórico)
    vector<Manutencao> historicoManutencoes;

    // 2. Realizando o Caso de Uso: Registrar Manutenção (RF-04)
    cout << "--- Criando OS 01 ---" << endl;
    Manutencao os1("28/11/2025", v1, m1);
    
    // 3. Adicionando detalhes (RF-05, RF-06)
    os1.registrarServico("Troca de oleo e verificacao de ruidos no motor.");
    os1.adicionarPeca(p1); // Adiciona Óleo
    os1.adicionarPeca(p2); // Adiciona Filtro

    // Salvando no histórico
    historicoManutencoes.push_back(os1);

    cout << "\n--- Criando OS 02 ---" << endl;
    Manutencao os2("29/11/2025", v2, m2);
    os2.registrarServico("Troca de pastilhas de freio dianteiras.");
    os2.adicionarPeca(p3);
    historicoManutencoes.push_back(os2);

    // 4. Exibindo Relatório / Consultando Histórico (RF-07, RF-08)
    // Simula a busca pela placa "ABC-1234"
    string buscaPlaca = "ABC-1234";
    cout << "\n>>> CONSULTA DE HISTORICO (Placa: " << buscaPlaca << ") <<<" << endl;
    
    bool encontrou = false;
    for (const auto& os : historicoManutencoes) {
        if (os.getPlacaVeiculo() == buscaPlaca) {
            os.exibirOrdemServico();
            encontrou = true;
        }
    }

    if (!encontrou) cout << "Nenhuma manutencao encontrada para este veiculo." << endl;

    // Limpeza de memória (Boas práticas C++)
    delete v1; delete v2;
    delete m1; delete m2;

    return 0;
}
