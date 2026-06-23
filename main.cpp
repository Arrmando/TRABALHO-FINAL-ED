#include <iostream>
#include <fstream>
#include <sstream>
#include <string>
#include <iomanip>
#include <algorithm>

#ifdef _WIN32
#include <windows.h>
#ifndef ENABLE_VIRTUAL_TERMINAL_PROCESSING
#define ENABLE_VIRTUAL_TERMINAL_PROCESSING 0x0004
#endif
#endif

// ANSI Escape Codes para formatação de texto colorida e estilizada no console
const std::string ANSI_RESET   = "\033[0m";
const std::string ANSI_BOLD    = "\033[1m";
const std::string ANSI_RED     = "\033[1;31m";
const std::string ANSI_GREEN   = "\033[1;32m";
const std::string ANSI_YELLOW  = "\033[1;33m";
const std::string ANSI_BLUE    = "\033[1;34m";
const std::string ANSI_MAGENTA = "\033[1;35m";
const std::string ANSI_CYAN    = "\033[1;36m";

// Estrutura de dados para armazenar informações de cada departamento
struct Departamento {
    std::string codigo;
    std::string nome;
    std::string palavras_chave[5]; // Vetor estático nativo contendo exatamente 5 palavras-chave
};

// Estrutura do Nó da Lista Encadeada
struct No {
    Departamento dado;
    No* proximo;

    No(const Departamento& dept) : dado(dept), proximo(nullptr) {}
};

// Classe para a Lista Encadeada Customizada (Estrutura de Dados pura)
class ListaDepartamentos {
private:
    No* cabeca;
    size_t tamanho;

public:
    ListaDepartamentos() : cabeca(nullptr), tamanho(0) {}

    // Destrutor para liberação de memória dinâmica (evita vazamentos)
    ~ListaDepartamentos() {
        No* atual = cabeca;
        while (atual != nullptr) {
            No* aux = atual;
            atual = atual->proximo;
            delete aux;
        }
    }

    // Insere um elemento no fim da lista encadeada (Complexidade O(N))
    void inserirNoFim(const Departamento& dept) {
        No* novo = new No(dept);
        if (cabeca == nullptr) {
            cabeca = novo;
        } else {
            No* atual = cabeca;
            while (atual->proximo != nullptr) {
                atual = atual->proximo;
            }
            atual->proximo = novo;
        }
        tamanho++;
    }

    size_t obterTamanho() const {
        return tamanho;
    }

    // Busca sequencial (linear) por uma palavra-chave
    bool buscarPorPalavraChave(const std::string& palavraBuscaNormalizada, Departamento& resultado) const {
        No* atual = cabeca;
        while (atual != nullptr) {
            for (int i = 0; i < 5; ++i) {
                // Compara a palavra buscada com a palavra-chave normalizada (removerAcentos externo)
                if (palavraBuscaNormalizada == removerAcentosExterno(atual->dado.palavras_chave[i])) {
                    resultado = atual->dado;
                    return true;
                }
            }
            atual = atual->proximo;
        }
        return false;
    }

    // Busca sequencial (linear) por um nome de departamento
    bool buscarPorDepartamento(const std::string& nomeDeptBuscaNormalizado, Departamento& resultado) const {
        No* atual = cabeca;
        while (atual != nullptr) {
            // Compara o nome buscado com o nome do departamento normalizado
            if (nomeDeptBuscaNormalizado == removerAcentosExterno(atual->dado.nome)) {
                resultado = atual->dado;
                return true;
            }
            atual = atual->proximo;
        }
        return false;
    }

    // Lista todos os elementos no terminal
    void listarTodos() const {
        No* atual = cabeca;
        while (atual != nullptr) {
            std::cout << std::left 
                      << std::setw(8) << atual->dado.codigo 
                      << std::setw(18) << atual->dado.nome;
            for (int i = 0; i < 5; ++i) {
                std::cout << atual->dado.palavras_chave[i];
                if (i < 4) std::cout << ", ";
            }
            std::cout << std::endl;
            atual = atual->proximo;
        }
    }

private:
    // Helper estático interno apenas para as buscas da classe
    static std::string removerAcentosExterno(std::string str);
};

// Remove acentos e converte para maiúsculo (Normalização de strings UTF-8 em português)
// Garante que buscas como "produção", "PRODUÇÃO", "producao" e "PRODUCAO" funcionem perfeitamente.
std::string removerAcentos(std::string str) {
    struct Substituicao {
        std::string utf8_char;
        std::string sem_acento;
    };

    static const Substituicao subs[] = {
        // Maiúsculas acentuadas -> Sem acento
        {"\xc3\x81", "A"}, // Á
        {"\xc3\x80", "A"}, // À
        {"\xc3\x82", "A"}, // Â
        {"\xc3\x83", "A"}, // Ã
        {"\xc3\x89", "E"}, // É
        {"\xc3\x8a", "E"}, // Ê
        {"\xc3\x8d", "I"}, // Í
        {"\xc3\x93", "O"}, // Ó
        {"\xc3\x94", "O"}, // Ô
        {"\xc3\x95", "O"}, // Õ
        {"\xc3\x9a", "U"}, // Ú
        {"\xc3\x87", "C"}, // Ç
        // Minúsculas acentuadas -> Sem acento
        {"\xc3\xa1", "A"}, // á
        {"\xc3\xa0", "A"}, // à
        {"\xc3\xa2", "A"}, // â
        {"\xc3\xa3", "A"}, // ã
        {"\xc3\xa9", "E"}, // é
        {"\xc3\xaa", "E"}, // ê
        {"\xc3\xad", "I"}, // í
        {"\xc3\xb3", "O"}, // ó
        {"\xc3\xb4", "O"}, // ô
        {"\xc3\xb5", "O"}, // õ
        {"\xc3\xba", "U"}, // ú
        {"\xc3\xa7", "C"}  // ç
    };

    // Substitui caracteres multibyte UTF-8
    for (const auto& sub : subs) {
        size_t pos = 0;
        while ((pos = str.find(sub.utf8_char, pos)) != std::string::npos) {
            str.replace(pos, sub.utf8_char.length(), sub.sem_acento);
            pos += sub.sem_acento.length();
        }
    }

    // Converte caracteres ASCII normais remanescentes para maiúsculo
    for (char &c : str) {
        if (c >= 'a' && c <= 'z') {
            c = c - 'a' + 'A';
        }
    }

    return str;
}

// Vincula a implementação do helper privado da classe à função global removerAcentos
std::string ListaDepartamentos::removerAcentosExterno(std::string str) {
    return removerAcentos(str);
}

// Carrega o arquivo txt e preenche a Lista Encadeada
bool carregarDados(const std::string& nomeArquivo, ListaDepartamentos& lista) {
    std::ifstream arquivo(nomeArquivo);
    if (!arquivo.is_open()) {
        std::cerr << ANSI_RED << "Erro: Não foi possível abrir o arquivo '" << nomeArquivo << "'." << ANSI_RESET << std::endl;
        return false;
    }

    std::string linha;
    while (std::getline(arquivo, linha)) {
        // Ignorar linhas vazias ou de espaçamento
        if (linha.empty()) continue;

        std::stringstream ss(linha);
        Departamento dept;
        
        // Ler código e nome do departamento (cada um sendo uma única palavra)
        if (!(ss >> dept.codigo >> dept.nome)) {
            continue; // Pular linha inválida ou mal-formada
        }

        // Ler exatamente 5 palavras-chave
        bool valido = true;
        for (int i = 0; i < 5; ++i) {
            if (!(ss >> dept.palavras_chave[i])) {
                valido = false;
                break;
            }
        }

        // Se a linha for válida, insere no fim da lista encadeada
        if (valido) {
            lista.inserirNoFim(dept);
        }
    }

    arquivo.close();
    return true;
}

// Opção 1: Pesquisar por Palavra-Chave
void buscarPalavraChaveMenu(const ListaDepartamentos& lista) {
    std::cout << "\n" << ANSI_CYAN << ">> OPÇÃO 1: Pesquisa por Palavra-Chave" << ANSI_RESET << std::endl;
    std::cout << "Digite a palavra-chave: ";
    std::string busca;
    std::cin >> busca;

    std::string buscaNorm = removerAcentos(busca);
    Departamento resultado;

    if (lista.buscarPorPalavraChave(buscaNorm, resultado)) {
        std::cout << "\n" << ANSI_GREEN << "✓ Palavra-chave encontrada!" << ANSI_RESET << std::endl;
        std::cout << "---------------------------------------------" << std::endl;
        std::cout << ANSI_BOLD << "Departamento: " << ANSI_RESET << ANSI_YELLOW << resultado.nome << ANSI_RESET << std::endl;
        std::cout << ANSI_BOLD << "Código:       " << ANSI_RESET << resultado.codigo << std::endl;
        std::cout << "---------------------------------------------" << std::endl;
    } else {
        std::cout << "\n" << ANSI_RED << "✗ Palavra-chave '" << busca << "' não foi encontrada." << ANSI_RESET << std::endl;
    }
}

// Opção 2: Pesquisar por Departamento
void buscarDepartamentoMenu(const ListaDepartamentos& lista) {
    std::cout << "\n" << ANSI_CYAN << ">> OPÇÃO 2: Pesquisa por Departamento" << ANSI_RESET << std::endl;
    std::cout << "Digite o nome do departamento: ";
    std::string busca;
    std::cin >> busca;

    std::string buscaNorm = removerAcentos(busca);
    Departamento resultado;

    if (lista.buscarPorDepartamento(buscaNorm, resultado)) {
        std::cout << "\n" << ANSI_GREEN << "✓ Departamento encontrado!" << ANSI_RESET << std::endl;
        std::cout << "---------------------------------------------" << std::endl;
        std::cout << ANSI_BOLD << "Código Identificador: " << ANSI_RESET << resultado.codigo << std::endl;
        std::cout << ANSI_BOLD << "Departamento:         " << ANSI_RESET << ANSI_YELLOW << resultado.nome << ANSI_RESET << std::endl;
        std::cout << ANSI_BOLD << "Palavras-Chave:       " << ANSI_RESET;
        for (int i = 0; i < 5; ++i) {
            std::cout << ANSI_MAGENTA << resultado.palavras_chave[i] << ANSI_RESET;
            if (i < 4) {
                std::cout << ", ";
            }
        }
        std::cout << std::endl;
        std::cout << "---------------------------------------------" << std::endl;
    } else {
        std::cout << "\n" << ANSI_RED << "✗ Departamento '" << busca << "' não foi encontrado." << ANSI_RESET << std::endl;
    }
}

// Listar todos os registros carregados no sistema
void listarDepartamentosMenu(const ListaDepartamentos& lista) {
    std::cout << "\n" << ANSI_CYAN << ">> Departamentos Importados na Lista Encadeada:" << ANSI_RESET << std::endl;
    std::cout << "--------------------------------------------------------------------------------" << std::endl;
    std::cout << ANSI_BOLD << std::left 
              << std::setw(8) << "Código" 
              << std::setw(18) << "Departamento" 
              << "Palavras-Chave" << ANSI_RESET << std::endl;
    std::cout << "--------------------------------------------------------------------------------" << std::endl;
    
    lista.listarTodos();
    
    std::cout << "--------------------------------------------------------------------------------" << std::endl;
}

int main() {
    // Configurar o terminal no Windows para UTF-8 e habilitar cores ANSI
#ifdef _WIN32
    SetConsoleCP(CP_UTF8);
    SetConsoleOutputCP(CP_UTF8);
    
    HANDLE hOut = GetStdHandle(STD_OUTPUT_HANDLE);
    if (hOut != INVALID_HANDLE_VALUE) {
        DWORD dwMode = 0;
        if (GetConsoleMode(hOut, &dwMode)) {
            dwMode |= ENABLE_VIRTUAL_TERMINAL_PROCESSING;
            SetConsoleMode(hOut, dwMode);
        }
    }
#endif

    ListaDepartamentos lista;
    std::string nomeArquivo = "dados.txt";

    std::cout << ANSI_BOLD << ANSI_BLUE << "=== Sistema de Busca de Departamentos (ED - Lista Encadeada) ===" << ANSI_RESET << std::endl;
    std::cout << "Importando arquivo '" << nomeArquivo << "'..." << std::endl;

    if (!carregarDados(nomeArquivo, lista)) {
        std::cout << ANSI_RED << "Verifique se o arquivo '" << nomeArquivo << "' está no mesmo diretório do executável." << ANSI_RESET << std::endl;
        std::cout << "Pressione Enter para fechar...";
        std::cin.get();
        return 1;
    }

    std::cout << ANSI_GREEN << "✓ Sucesso: " << lista.obterTamanho() << " nós inseridos na lista encadeada." << ANSI_RESET << "\n\n";

    int opcao = 0;
    do {
        std::cout << ANSI_BOLD << "==================== MENU ====================" << ANSI_RESET << std::endl;
        std::cout << ANSI_YELLOW << "1." << ANSI_RESET << " Pesquisar Palavra-Chave" << std::endl;
        std::cout << ANSI_YELLOW << "2." << ANSI_RESET << " Pesquisar Departamento" << std::endl;
        std::cout << ANSI_YELLOW << "3." << ANSI_RESET << " Listar Toda a Lista Encadeada" << std::endl;
        std::cout << ANSI_YELLOW << "4." << ANSI_RESET << " Sair" << std::endl;
        std::cout << "==============================================" << std::endl;
        std::cout << "Escolha uma opção: ";
        
        if (!(std::cin >> opcao)) {
            std::cin.clear(); // Limpar flag de erro
            std::cin.ignore(10000, '\n'); // Limpar buffer do terminal
            std::cout << ANSI_RED << "\nOpção inválida. Digite um número de 1 a 4." << ANSI_RESET << "\n\n";
            continue;
        }

        switch (opcao) {
            case 1:
                buscarPalavraChaveMenu(lista);
                std::cout << "\n";
                break;
            case 2:
                buscarDepartamentoMenu(lista);
                std::cout << "\n";
                break;
            case 3:
                listarDepartamentosMenu(lista);
                std::cout << "\n";
                break;
            case 4:
                std::cout << ANSI_BLUE << "\nSaindo do programa. Até logo!" << ANSI_RESET << std::endl;
                break;
            default:
                std::cout << ANSI_RED << "\nOpção inválida. Digite um número de 1 a 4." << ANSI_RESET << "\n\n";
        }
    } while (opcao != 4);

    return 0;
}
