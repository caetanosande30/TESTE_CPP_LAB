/*
 * LABORATORIO II (C++) - Teste
 * Licenciatura em Informatica - 2o ano
 * Data: 03/06/2026
 * Versao compativel com Dev-C++ (MinGW / C++11)
 *
 * INSTRUCAO: Em Dev-C++, va em:
 *   Ferramentas > Opcoes do Compilador > aba Compilador
 *   Marque "Adicionar os seguintes comandos ao compilador" e escreva: -std=c++11
 * Ou use esta versao que evita recursos problemáticos no MinGW antigo.
 */

#include <iostream>
#include <string>
#include <vector>
#include <fstream>
#include <iomanip>
#include <algorithm>
#include <cstdlib>  // atoi, atof

using namespace std;

// ============================================================
// QUESTAO 1: Classe Abstrata Base - Pessoa
// ============================================================
class Pessoa {
protected:
    string nome;
    int    idade;
    string sexo;

public:
    Pessoa(const string& nome, int idade, const string& sexo)
        : nome(nome), idade(idade), sexo(sexo) {}

    virtual ~Pessoa() {}

    string getNome()  const { return nome;  }
    int    getIdade() const { return idade; }
    string getSexo()  const { return sexo;  }

    void setNome (const string& n) { nome  = n; }
    void setIdade(int i)           { idade = i; }
    void setSexo (const string& s) { sexo  = s; }

    virtual void mostrarDados() const = 0;
};


// ============================================================
// QUESTAO 2.1: Classe Derivada - Estudante
// ============================================================
class Estudante : public Pessoa {
private:
    string numeroEstudante;
    string curso;
    double notas[3];

public:
    Estudante(const string& nome, int idade, const string& sexo,
              const string& numero, const string& curso,
              double testeI, double testeII, double trabalho)
        : Pessoa(nome, idade, sexo),
          numeroEstudante(numero), curso(curso)
    {
        notas[0] = testeI;
        notas[1] = testeII;
        notas[2] = trabalho;
    }

    string getNumeroEstudante() const { return numeroEstudante; }
    string getCurso()           const { return curso; }
    double getNota(int i)       const { return (i >= 0 && i < 3) ? notas[i] : 0; }

    void setNumeroEstudante(const string& n) { numeroEstudante = n; }
    void setCurso(const string& c)           { curso = c; }
    void setNota(int i, double v)            { if (i >= 0 && i < 3) notas[i] = v; }

    double calcularMedia() const {
        return (notas[0] + notas[1] + notas[2]) / 3.0;
    }

    string verificarAprovacao() const {
        double media = calcularMedia();
        if (media >= 14.0) return "Dispensado";
        if (media >= 10.0) return "Admitido";
        return "Reprovado";
    }

    void mostrarDados() const {
        cout << "\n+------------------------------- ESTUDANTE -------------------------------+" << endl;
        cout << "  Nome            : " << nome << endl;
        cout << "  Idade           : " << idade << " anos" << endl;
        cout << "  Sexo            : " << sexo  << endl;
        cout << "  Numero          : " << numeroEstudante << endl;
        cout << "  Curso           : " << curso << endl;
        cout << fixed << setprecision(2);
        cout << "  Teste I         : " << notas[0] << endl;
        cout << "  Teste II        : " << notas[1] << endl;
        cout << "  Trabalho        : " << notas[2] << endl;
        cout << "  Media           : " << calcularMedia() << endl;
        cout << "  Estado          : " << verificarAprovacao() << endl;
        cout << "+-------------------------------------------------------------------------+" << endl;
    }
};


// ============================================================
// QUESTAO 2.2: Classe Derivada - Professor
// ============================================================
class Professor : public Pessoa {
private:
    string codigoProfessor;
    string disciplina;
    double salario;

public:
    Professor(const string& nome, int idade, const string& sexo,
              const string& codigo, const string& disciplina, double salario)
        : Pessoa(nome, idade, sexo),
          codigoProfessor(codigo), disciplina(disciplina), salario(salario) {}

    string getCodigoProfessor() const { return codigoProfessor; }
    string getDisciplina()      const { return disciplina; }
    double getSalario()         const { return salario; }

    void setCodigoProfessor(const string& c) { codigoProfessor = c; }
    void setDisciplina(const string& d)      { disciplina = d; }
    void setSalario(double s)                { salario = s; }

    void aumentarSalario(double percentual) {
        salario += salario * (percentual / 100.0);
    }

    void mostrarDados() const {
        cout << "\n+------------------------------- PROFESSOR --------------------------------+" << endl;
        cout << "  Nome            : " << nome << endl;
        cout << "  Idade           : " << idade << " anos" << endl;
        cout << "  Sexo            : " << sexo  << endl;
        cout << "  Codigo          : " << codigoProfessor << endl;
        cout << "  Disciplina      : " << disciplina << endl;
        cout << fixed << setprecision(2);
        cout << "  Salario         : " << salario << " MT" << endl;
        cout << "+-------------------------------------------------------------------------+" << endl;
    }
};


// ============================================================
// QUESTAO 3: Classe Gerenciadora
// ============================================================
class SistemaEscolar {
private:
    static const int MAX_ESTUDANTES = 10;
    static const int MAX_PROFESSORES = 5;

    vector<Estudante*>  estudantes;
    vector<Professor*>  professores;

    double lerDouble(const string& prompt) {
        double val;
        while (true) {
            cout << prompt;
            if (cin >> val) { cin.ignore(); return val; }
            cin.clear();
            cin.ignore(1000, '\n');
            cout << "  [!] Valor invalido. Tente novamente.\n";
        }
    }

    int lerInt(const string& prompt) {
        int val;
        while (true) {
            cout << prompt;
            if (cin >> val) { cin.ignore(); return val; }
            cin.clear();
            cin.ignore(1000, '\n');
            cout << "  [!] Valor invalido. Tente novamente.\n";
        }
    }

public:
    ~SistemaEscolar() {
        for (int i = 0; i < (int)estudantes.size();  i++) delete estudantes[i];
        for (int i = 0; i < (int)professores.size(); i++) delete professores[i];
    }

    // ---- Cadastrar Estudante ----
    void cadastrarEstudante() {
        if ((int)estudantes.size() >= MAX_ESTUDANTES) {
            cout << "  [!] Limite de " << MAX_ESTUDANTES << " estudantes atingido.\n";
            return;
        }
        cout << "\n--- Cadastro de Estudante ---\n";
        string nome, sexo, numero, curso;
        int idade;

        cout << "  Nome           : "; getline(cin, nome);
        idade = lerInt  ("  Idade         : ");
        cout << "  Sexo (M/F)     : "; getline(cin, sexo);
        cout << "  Numero Estud.  : "; getline(cin, numero);
        cout << "  Curso          : "; getline(cin, curso);
        double t1 = lerDouble("  Nota Teste I   : ");
        double t2 = lerDouble("  Nota Teste II  : ");
        double tr = lerDouble("  Nota Trabalho  : ");

        estudantes.push_back(new Estudante(nome, idade, sexo, numero, curso, t1, t2, tr));
        cout << "  [OK] Estudante cadastrado com sucesso!\n";
    }

    // ---- Cadastrar Professor ----
    void cadastrarProfessor() {
        if ((int)professores.size() >= MAX_PROFESSORES) {
            cout << "  [!] Limite de " << MAX_PROFESSORES << " professores atingido.\n";
            return;
        }
        cout << "\n--- Cadastro de Professor ---\n";
        string nome, sexo, codigo, disciplina;
        int idade;

        cout << "  Nome           : "; getline(cin, nome);
        idade = lerInt  ("  Idade         : ");
        cout << "  Sexo (M/F)     : "; getline(cin, sexo);
        cout << "  Codigo Prof.   : "; getline(cin, codigo);
        cout << "  Disciplina     : "; getline(cin, disciplina);
        double salario = lerDouble("  Salario (MT)   : ");

        professores.push_back(new Professor(nome, idade, sexo, codigo, disciplina, salario));
        cout << "  [OK] Professor cadastrado com sucesso!\n";
    }

    // ---- Listar Estudantes ----
    void listarEstudantes() const {
        if (estudantes.empty()) { cout << "  Nenhum estudante cadastrado.\n"; return; }
        cout << "\n========== LISTA DE ESTUDANTES (" << estudantes.size() << ") ==========\n";
        for (int i = 0; i < (int)estudantes.size(); i++) estudantes[i]->mostrarDados();
    }

    // ---- Listar Professores ----
    void listarProfessores() const {
        if (professores.empty()) { cout << "  Nenhum professor cadastrado.\n"; return; }
        cout << "\n========== LISTA DE PROFESSORES (" << professores.size() << ") ==========\n";
        for (int i = 0; i < (int)professores.size(); i++) professores[i]->mostrarDados();
    }

    // ---- Pesquisar por Nome ----
    void pesquisarPorNome() const {
        cout << "  Nome a pesquisar: ";
        string busca;
        getline(cin, busca);

        string buscaLow = busca;
        transform(buscaLow.begin(), buscaLow.end(), buscaLow.begin(), ::tolower);

        bool encontrado = false;

        for (int i = 0; i < (int)estudantes.size(); i++) {
            string nomeLow = estudantes[i]->getNome();
            transform(nomeLow.begin(), nomeLow.end(), nomeLow.begin(), ::tolower);
            if (nomeLow.find(buscaLow) != string::npos) {
                estudantes[i]->mostrarDados();
                encontrado = true;
            }
        }
        for (int i = 0; i < (int)professores.size(); i++) {
            string nomeLow = professores[i]->getNome();
            transform(nomeLow.begin(), nomeLow.end(), nomeLow.begin(), ::tolower);
            if (nomeLow.find(buscaLow) != string::npos) {
                professores[i]->mostrarDados();
                encontrado = true;
            }
        }
        if (!encontrado) cout << "  Nenhum registo encontrado para \"" << busca << "\".\n";
    }

    // ---- Remover Registro ----
    void removerRegistro() {
        cout << "\n  Remover: (1) Estudante  (2) Professor: ";
        int tipo; cin >> tipo; cin.ignore();

        if (tipo == 1) {
            if (estudantes.empty()) { cout << "  Nenhum estudante cadastrado.\n"; return; }
            cout << "  Numero do estudante a remover: ";
            string id; getline(cin, id);
            for (vector<Estudante*>::iterator it = estudantes.begin(); it != estudantes.end(); ++it) {
                if ((*it)->getNumeroEstudante() == id) {
                    delete *it;
                    estudantes.erase(it);
                    cout << "  [OK] Estudante removido.\n";
                    return;
                }
            }
            cout << "  [!] Estudante nao encontrado.\n";
        } else if (tipo == 2) {
            if (professores.empty()) { cout << "  Nenhum professor cadastrado.\n"; return; }
            cout << "  Codigo do professor a remover: ";
            string id; getline(cin, id);
            for (vector<Professor*>::iterator it = professores.begin(); it != professores.end(); ++it) {
                if ((*it)->getCodigoProfessor() == id) {
                    delete *it;
                    professores.erase(it);
                    cout << "  [OK] Professor removido.\n";
                    return;
                }
            }
            cout << "  [!] Professor nao encontrado.\n";
        } else {
            cout << "  Opcao invalida.\n";
        }
    }

    // ---- Verificar Aprovacao ----
    void verificarAprovacao() const {
        if (estudantes.empty()) { cout << "  Nenhum estudante cadastrado.\n"; return; }
        cout << "  Numero do estudante: ";
        string id; getline(cin, id);
        for (int i = 0; i < (int)estudantes.size(); i++) {
            if (estudantes[i]->getNumeroEstudante() == id) {
                cout << fixed << setprecision(2);
                cout << "  Estudante : " << estudantes[i]->getNome() << endl;
                cout << "  Media     : " << estudantes[i]->calcularMedia() << endl;
                cout << "  Estado    : " << estudantes[i]->verificarAprovacao() << endl;
                return;
            }
        }
        cout << "  [!] Estudante nao encontrado.\n";
    }

    // ---- Aumentar Salario ----
    void aumentarSalario() {
        if (professores.empty()) { cout << "  Nenhum professor cadastrado.\n"; return; }
        cout << "  Codigo do professor: ";
        string id; getline(cin, id);
        for (int i = 0; i < (int)professores.size(); i++) {
            if (professores[i]->getCodigoProfessor() == id) {
                cout << "  Salario actual: " << fixed << setprecision(2) << professores[i]->getSalario() << " MT\n";
                cout << "  Percentual de aumento (%): ";
                double perc; cin >> perc; cin.ignore();
                professores[i]->aumentarSalario(perc);
                cout << "  [OK] Novo salario: " << professores[i]->getSalario() << " MT\n";
                return;
            }
        }
        cout << "  [!] Professor nao encontrado.\n";
    }

    // ---- Salvar em Arquivo ----
    void salvarEmArquivo() const {
        ofstream arq("dados_escola.txt");
        if (!arq.is_open()) { cout << "  [!] Erro ao abrir arquivo.\n"; return; }

        arq << "=== ESTUDANTES ===" << endl;
        for (int i = 0; i < (int)estudantes.size(); i++) {
            Estudante* e = estudantes[i];
            arq << "ESTUDANTE|" << e->getNome() << "|" << e->getIdade() << "|"
                << e->getSexo() << "|" << e->getNumeroEstudante() << "|"
                << e->getCurso() << "|" << e->getNota(0) << "|"
                << e->getNota(1) << "|" << e->getNota(2) << endl;
        }
        arq << "=== PROFESSORES ===" << endl;
        for (int i = 0; i < (int)professores.size(); i++) {
            Professor* p = professores[i];
            arq << "PROFESSOR|" << p->getNome() << "|" << p->getIdade() << "|"
                << p->getSexo() << "|" << p->getCodigoProfessor() << "|"
                << p->getDisciplina() << "|" << p->getSalario() << endl;
        }
        arq.close();
        cout << "  [OK] Dados salvos em 'dados_escola.txt'.\n";
    }

    // ---- Ler do Arquivo ----
    void lerDoArquivo() {
        ifstream arq("dados_escola.txt");
        if (!arq.is_open()) { cout << "  [!] Arquivo nao encontrado.\n"; return; }

        for (int i = 0; i < (int)estudantes.size();  i++) delete estudantes[i];
        for (int i = 0; i < (int)professores.size(); i++) delete professores[i];
        estudantes.clear();
        professores.clear();

        string linha;
        while (getline(arq, linha)) {
            if (linha.size() >= 10 && linha.substr(0, 10) == "ESTUDANTE|") {
                vector<string> campos;
                string token;
                for (int i = 0; i < (int)linha.size(); i++) {
                    if (linha[i] == '|') { campos.push_back(token); token.clear(); }
                    else token += linha[i];
                }
                campos.push_back(token);
                if (campos.size() == 9 && (int)estudantes.size() < MAX_ESTUDANTES) {
                    estudantes.push_back(new Estudante(
                        campos[1], atoi(campos[2].c_str()), campos[3],
                        campos[4], campos[5],
                        atof(campos[6].c_str()), atof(campos[7].c_str()), atof(campos[8].c_str())
                    ));
                }
            } else if (linha.size() >= 10 && linha.substr(0, 10) == "PROFESSOR|") {
                vector<string> campos;
                string token;
                for (int i = 0; i < (int)linha.size(); i++) {
                    if (linha[i] == '|') { campos.push_back(token); token.clear(); }
                    else token += linha[i];
                }
                campos.push_back(token);
                if (campos.size() == 7 && (int)professores.size() < MAX_PROFESSORES) {
                    professores.push_back(new Professor(
                        campos[1], atoi(campos[2].c_str()), campos[3],
                        campos[4], campos[5], atof(campos[6].c_str())
                    ));
                }
            }
        }
        arq.close();
        cout << "  [OK] " << estudantes.size() << " estudante(s) e "
             << professores.size() << " professor(es) carregados.\n";
    }

    // ============================================================
    // QUESTAO 4: Polimorfismo em tempo de execucao (Late Binding)
    // ============================================================
    void demonstrarPolimorfismo() const {
        cout << "\n====== POLIMORFISMO (Late Binding) ======\n";
        cout << "  Colecao de ponteiros Pessoa* percorrida:\n";

        vector<Pessoa*> colecao;
        for (int i = 0; i < (int)estudantes.size();  i++) colecao.push_back(estudantes[i]);
        for (int i = 0; i < (int)professores.size(); i++) colecao.push_back(professores[i]);

        if (colecao.empty()) {
            cout << "  Nenhum registo cadastrado ainda.\n";
            return;
        }
        for (int i = 0; i < (int)colecao.size(); i++) {
            colecao[i]->mostrarDados();
        }
    }
};


// ============================================================
// QUESTAO 5: Funcao main() com menu interativo
// ============================================================
int main() {
    SistemaEscolar sistema;
    int opcao;

    cout << "  =============================================\n";
    cout << "   SISTEMA ESCOLAR - Laboratorio II (C++)\n";
    cout << "  =============================================\n";

    do {
        cout << "\n  ========== MENU PRINCIPAL ==========\n";
        cout << "   1. Cadastrar estudante\n";
        cout << "   2. Cadastrar professor\n";
        cout << "   3. Mostrar estudantes\n";
        cout << "   4. Mostrar professores\n";
        cout << "   5. Pesquisar pessoa (por nome)\n";
        cout << "   6. Remover pessoa\n";
        cout << "   7. Verificar aprovacao de estudante\n";
        cout << "   8. Aumentar salario de professor\n";
        cout << "   9. Salvar dados em arquivo (.txt)\n";
        cout << "  10. Ler dados do arquivo (.txt)\n";
        cout << "  11. Demonstrar polimorfismo\n";
        cout << "   0. Sair\n";
        cout << "  =====================================\n";
        cout << "  Opcao: ";

        if (!(cin >> opcao)) {
            cin.clear(); cin.ignore(1000, '\n');
            cout << "  Opcao invalida.\n";
            continue;
        }
        cin.ignore();

        switch (opcao) {
            case  1: sistema.cadastrarEstudante();    break;
            case  2: sistema.cadastrarProfessor();    break;
            case  3: sistema.listarEstudantes();      break;
            case  4: sistema.listarProfessores();     break;
            case  5: sistema.pesquisarPorNome();      break;
            case  6: sistema.removerRegistro();       break;
            case  7: sistema.verificarAprovacao();    break;
            case  8: sistema.aumentarSalario();       break;
            case  9: sistema.salvarEmArquivo();       break;
            case 10: sistema.lerDoArquivo();          break;
            case 11: sistema.demonstrarPolimorfismo();break;
            case  0: cout << "  Ate logo!\n";         break;
            default: cout << "  Opcao invalida.\n";  break;
        }
    } while (opcao != 0);

    return 0;
}
