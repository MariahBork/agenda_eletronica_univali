#include <iostream>
#include <string> //manipulação de strings
#include "my_lib.h" //personalizada

// COMPATIBILIDADE ENTRE SISTEMAS
// O projeto usava <windows.h> apenas para limpar a tela (system("cls")) e para
// acertar o encoding do console (SetConsoleOutputCP). Isso fazia o programa
// compilar só no Windows. As duas coisas agora são condicionais: no Windows
// seguem funcionando como antes, nos outros sistemas a limpeza usa "clear" e o
// console já é UTF-8 por padrão.
#ifdef _WIN32
    #include <windows.h>
    #define LIMPAR_TELA "cls"
    #define AJUSTAR_ENCODING() SetConsoleOutputCP(CP_UTF8)
#else
    #define LIMPAR_TELA "clear"
    #define AJUSTAR_ENCODING() ((void)0)
#endif

//1ª FUNÇÃO (booleana) - inserir um contato na agenda
template <typename T, int MAX>
bool insere(Agenda<T, MAX>& agenda, T contato) {
    //verifica se ainda há espaço na agenda
    if (agenda.quantidade < MAX) {
        agenda.contatos[agenda.quantidade] = contato; //adiciona o contato
        agenda.quantidade++; //incrementa a quantidade de contatos
        return true; //inserção bem-sucedida
    }
    return false; //agenda cheia
}

//1ª FUNÇÃO (void) CP - adicionar um contato pessoal à agenda
template <typename T, int MAX>
void addContact(Agenda<ContatoPessoal<T>, MAX> &agenda) {
    ContatoPessoal<T> contato; //cria um novo contato pessoal
    int sizeContatos = agenda.quantidade; //obtém a quantidade atual de contatos
    if(MAX <= sizeContatos) { //verifica se a agenda está cheia
        cout << "Sua lista de contatos está cheia!" << endl;
        return;
    }
    //solicita informações do contato ao usuário
    cout << "Informe o ID do contato: ";
    cin >> contato.ID;
    cout << "Informe o CPF do contato: ";
    cin >> contato.CPF;
    cout << "Informe o Celular do contato: ";
    cin >> contato.cel;
    cout << "Informe o nome do contato: ";
    cin >> contato.nome;

    //insere o contato na agenda
    if(insere(agenda, contato)) {
        cout << "Contato inserido com sucesso";
    } else { //NÃO insere caso a agenda esteja cheia
        cout << "Agenda está cheia";
    }
}

//1ª FUNÇÃO (void) CC - adicionar um contato comercial à agenda
template <typename T, int MAX>
void addContact(Agenda<ContatoComercial<T>, MAX> &agenda) {
    ContatoComercial<T> contato; //cria um novo contato comercial
    int sizeContatos = agenda.quantidade; //obtém a quantidade atual de contatos
    if(MAX <= sizeContatos) { //verifica se a agenda está cheia
        cout << "Sua lista de contatos está cheia!" << endl;
        return;
    }

    //solicita informações do contato ao usuário
    cout << "Informe o ID do contato: ";
    cin >> agenda.contatos[sizeContatos].ID;
    cout << "Informe o CNPJ do contato: ";
    cin >> agenda.contatos[sizeContatos].CNPJ;
    cout << "Informe o telefone comercial do contato: ";
    cin >> agenda.contatos[sizeContatos].tel;
    cout << "Informe o nome da empresa do contato: ";
    cin >> agenda.contatos[sizeContatos].empresa;

    //insere o contato na agenda
    if(insere(agenda, contato)) {
        cout << "Contato inserido com sucesso";
    } else { //NÃO insere caso a agenda esteja cheia
        cout << "Agenda está cheia";
    }
}

//2ª FUNÇÃO (void) CP - remover um contato pessoal da agenda
template <typename T, int MAX>
void removeContact(Agenda<ContatoPessoal<T>, MAX> &agenda) {
    int choice = 0; //variável para armazenar a escolha do usuário
    int sizeContatos = agenda.quantidade; //obtém a quantidade atual de contatos
    if(sizeContatos == 0) { //agenda vazia: não há o que operar
        cout << "Sua agenda está vazia!" << endl;
        return;
    }
    //pergunta pro usuário como deseja remover o contato
    cout << "Escolha entre remover pelo ID ou pelo nome do contato: " << endl;
    cout << "1. ID" << endl;
    cout << "2. Nome" << endl;
    cin >> choice;

    //remoção pelo ID
    if(choice == 1) {
        int IDContato; //variável para armazenar o ID do contato a ser removido
        bool found = false; //booleano para verificar se o contato foi encontrado
        cout << "Digite o ID do contato: ";
        cin >> IDContato;
        for(int i = 0; i < sizeContatos; i++) { //percorre todos os contatos na agenda
            if(agenda.contatos[i].ID == IDContato) { //verifica se o ID corresponde
                for (int j = i; j < sizeContatos - 1; j++) { //loop para deslocar os contatos
                agenda.contatos[j] = agenda.contatos[j + 1]; //desloca o contato seguinte para a posição atual
                }
                agenda.quantidade--; //decrementa o contador de contatos na agenda
                found = true; //marca que o contato foi encontrado e removido
                cout << "Contato removido com sucesso!" << endl;
                break;
            }
        }
        if (!found) { //se o contador NÃO foi encontrado
            cout << "Contato não encontrado!" << endl;
        }
    }
    //remoção pelo nome
    if(choice == 2) {
        string nomeContato; //variável para armazenar o nome do contato a ser removido
        bool found = false; //booleano para verificar se o contato foi encontrado
        cout << "Digite o nome do contato: ";
        cin >> nomeContato;
        for(int i = 0; i < sizeContatos; i++) { //percorre todos os contatos na agenda
            if(agenda.contatos[i].nome == nomeContato) { //verifica se o nome corresponde
                for (int j = i; j < sizeContatos - 1; j++) { //loop para deslocar os contatos
                agenda.contatos[j] = agenda.contatos[j + 1]; //desloca o contato seguinte para a posição atual
                }
                agenda.quantidade--; //decrementa o contador de contatos na agenda
                found = true; //marca que o contato foi encontrado e removido
                cout << "Contato removido com sucesso!" << endl;
                break;
            }
        }
        if (!found) { //se o contato NÃO foi encontrado
            cout << "Contato não encontrado!" << endl;
        }
    }
}

//2ª FUNÇÃO (void) CC - remover um contato comercial da agenda
template <typename T, int MAX>
void removeContact(Agenda<ContatoComercial<T>, MAX> &agenda) {
    int choice = 0; //variável para armazenar a escolha do usuário
    int sizeContatos = agenda.quantidade; //obtém a quantidade atual de contatos
    if(sizeContatos == 0) { //agenda vazia: não há o que operar
        cout << "Sua agenda está vazia!" << endl;
        return;
    }
    //pergunta pro usuário como deseja remover o contato
    cout << "Escolha entre remover pelo ID ou pelo nome da empresa: " << endl;
    cout << "1. ID" << endl;
    cout << "2. Nome da Empresa" << endl;
    cin >> choice;

    //remoção pelo ID
    if(choice == 1) {
        int IDContato; //variável para armazenar o ID do contato a ser removido
        bool found = false; //booleano para verificar se o contato foi encontrado
        cout << "Digite o ID do contato: ";
        cin >> IDContato;
        for(int i = 0; i < sizeContatos; i++) { //percorre todos os contatos na agenda
            if(agenda.contatos[i].ID == IDContato) { //verifica se o ID corresponde
                for (int j = i; j < sizeContatos - 1; j++) { //loop para deslocar os contatos
                    agenda.contatos[j] = agenda.contatos[j + 1]; //desloca o contato seguinte para a posição atual
                }
                agenda.quantidade--; //decrementa o contador de contatos na agenda
                found = true; //marca que o contato foi encontrado e removido
                cout << "Contato removido com sucesso!" << endl;
                break;
            }
        }
        if (!found) { //se o contato NÃO foi encontrado
            cout << "Contato não encontrado!" << endl;
        }
    }
    //remoção pelo nome da empresa
    if(choice == 2) {
        string nomeContato; //variável para armazenar o nome da empresa do contato a ser removido
        bool found = false; //booleano para verificar se o contato foi encontrado
        cout << "Digite o nome da empresa: ";
        cin >> nomeContato;
        for(int i = 0; i < sizeContatos; i++) { //percorre todos os contatos na agenda
            if(agenda.contatos[i].empresa == nomeContato) { //verifica se o nome corresponde
                for (int j = i; j < sizeContatos - 1; j++) { //loop para deslocar os contatos
                    agenda.contatos[j] = agenda.contatos[j + 1]; //desloca o contato seguinte para a posição atual
                }
                agenda.quantidade--; //decrementa o contador de contatos na agenda
                found = true; //marca que o contato foi encontrado e removido
                cout << "Contato removido com sucesso!" << endl;
                break;
            }
        }
        if (!found) { //se o contato NÃO foi encontrado
            cout << "Contato não encontrado!" << endl;
        }
    }
}

//3ª FUNÇÃO (void) CP - pesquisar um contato pessoal na agenda
template <typename T, int MAX>
void getContact(Agenda<ContatoPessoal<T>, MAX>const &agenda) {
    int choice; //variável para armazenar a escolha do usuário
    int sizeContatos = agenda.quantidade; //obtém a quantidade atual de contatos
    if(sizeContatos == 0) { //agenda vazia: não há o que operar
        cout << "Sua agenda está vazia!" << endl;
        return;
    }

    //pergunta pro usuário como deseja pesquisar o contato
    cout << "Escolha entre pesquisar pelo ID ou pelo nome do contato: " << endl;
    cout << "1. ID" << endl;
    cout << "2. Nome" << endl;
    cin >> choice;

    //pesquisa pelo ID
    if(choice == 1) {
        int IDContato; //variável para armazenar o ID do contato a ser pesquisado
        bool found = false; //booleano para verificar se o contato foi encontrado
        cout << "Digite o ID do contato: ";
        cin >> IDContato;
        for(int i = 0; i < sizeContatos; i++) { //percorre todos os contatos na agenda
            if(agenda.contatos[i].ID == IDContato) { //verifica se o ID corresponde
                cout << "ID do contato: " << agenda.contatos[i].ID << endl;
                cout << "Nome do contato: " << agenda.contatos[i].nome << endl;
                cout << "CPF do contato: " << agenda.contatos[i].CPF << endl;
                cout << "Celular do contato: " << agenda.contatos[i].cel << endl;
                found = true;
                break;
            }
        }
        if (!found) {
            cout << "Contato não encontrado!" << endl;
        }
    }
    //pesquisa pelo nome
    if(choice == 2) {
        string nomeContato; //variável para armazenar o nome do contato a ser pesquisado
        bool found = false; //booleano para verificar se o contato foi encontrado
        cout << "Digite o nome do contato: ";
        cin >> nomeContato;
        for(int i = 0; i < sizeContatos; i++) { //percorre todos os contatos na agenda
            if(agenda.contatos[i].nome == nomeContato) { //verifica se o nome corresponde
                cout << "ID do contato: " << agenda.contatos[i].ID << endl;
                cout << "Nome do contato: " << agenda.contatos[i].nome << endl;
                cout << "CPF do contato: " << agenda.contatos[i].CPF << endl;
                cout << "Celular do contato: " << agenda.contatos[i].cel << endl;
                found = true;
                break;
            }
        }
        if (!found) { //se o contato NÃO foi encontrado
            cout << "Contato não encontrado!" << endl;
        }
    }
}

//3ª FUNÇÃO (void) CC - pesquisar um contato comercial na agenda
template <typename T, int MAX>
void getContact(Agenda<ContatoComercial<T>, MAX>const &agenda) {
    int choice; //variável para armazenar a escolha do usuário
    int sizeContatos = agenda.quantidade; //obtém a quantidade atual de contatos
    if(sizeContatos == 0) { //agenda vazia: não há o que operar
        cout << "Sua agenda está vazia!" << endl;
        return;
    }

    //solicita ao usuário como deseja pesquisar o contato
    cout << "Escolha entre pesquisar pelo ID ou pelo nome da empresa: " << endl;
    cout << "1. ID" << endl;
    cout << "2. Nome" << endl;
    cin >> choice;

    //pesquisa pelo ID
    if(choice == 1) {
        int IDContato; //variável para armazenar o ID do contato a ser pesquisado
        bool found = false; //booleano para verificar se o contato foi encontrado
        cout << "Digite o ID do contato: ";
        cin >> IDContato;
        for(int i = 0; i < sizeContatos; i++) { //percorre todos os contatos na agenda
            if(agenda.contatos[i].ID == IDContato) { //verifica se o ID corresponde
                cout << "ID do contato: " << agenda.contatos[i].ID << endl;
                cout << "Nome da empresa: " << agenda.contatos[i].empresa << endl;
                cout << "CNPJ do contato: " << agenda.contatos[i].CNPJ << endl;
                cout << "Telefone do contato: " << agenda.contatos[i].tel << endl;
                found = true;
                break;
            }
        }
        if (!found) { //se o contato NÃO foi encontrado
            cout << "Contato não encontrado!" << endl;
        }
    }
    //pesquisa pelo nome da empresa
    if(choice == 2) {
        string nomeContato; //variável para armazenar o nome da empresa do contato a ser pesquisado
        bool found = false; //booleano para verificar se o contato foi encontrado
        cout << " Digite o nome da empresa: ";
        cin >> nomeContato;
        for(int i = 0; i < sizeContatos; i++) { //percorre todos os contatos na agenda
            if(agenda.contatos[i].empresa == nomeContato) { //verifica se o nome corresponde
                cout << "ID do contato: " << agenda.contatos[i].ID << endl;
                cout << "Nome da empresa: " << agenda.contatos[i].empresa << endl;
                cout << "CNPJ do contato: " << agenda.contatos[i].CNPJ << endl;
                cout << "Telefone do contato: " << agenda.contatos[i].tel << endl;
                found = true;
                break;
            }
        }
        if (!found) { //se o contato NÃO foi encontrado
            cout << "Contato não encontrado!" << endl;
        }
    }
}

//4ª FUNÇÃO (void) CP - ordenar a agenda de contatos pessoais
template <typename T, int MAX>
void ordenarAgenda(Agenda<ContatoPessoal<T>, MAX> &agenda) {
   int sizeContatos = agenda.quantidade; //obtém o número de contatos na agenda
    for (int i = 0; i < sizeContatos - 1; i++) { //loop externo para percorrer a agenda
        for (int j = 0; j < sizeContatos - i - 1; j++) { //loop interno para comparar os contatos
            if (agenda.contatos[j].nome > agenda.contatos[j + 1].nome) {
                //verifica se o nome do contato atual é maior que o do próximo
                //se for, troca os contatos
                ContatoPessoal<T> temp = agenda.contatos[j]; //cria uma variável temporária para armazenar o contato atual
                agenda.contatos[j] = agenda.contatos[j + 1]; //atribui o próximo contato ao atual
                agenda.contatos[j + 1] = temp; //atribui o contato temporário ao próximo
            }
        }
    }
}

//4ª FUNÇÃO (void) CC - ordenar a agenda de contatos comerciais
template <typename T, int MAX>
void ordenarAgenda(Agenda<ContatoComercial<T>, MAX> &agenda) {
   int sizeContatos = agenda.quantidade; //obtém o número de contatos na agenda
    for (int i = 0; i < sizeContatos - 1; i++) { //loop externo para percorrer a agenda
        for (int j = 0; j < sizeContatos - i - 1; j++) { //loop interno para comparar os contatos
            if (agenda.contatos[j].empresa > agenda.contatos[j + 1].empresa) {
                //verifica se o nome da empresa do contato atual é maior que o do próximo
                //se for, troca os contatos
                ContatoComercial<T> temp = agenda.contatos[j]; //cria uma variável temporária para armazenar o contato atual
                agenda.contatos[j] = agenda.contatos[j + 1]; //atribui o próximo contato ao atual
                agenda.contatos[j + 1] = temp; //atribui o contato temporário ao próximo
            }
        }
    }
}

//5ª FUNÇÃO (void) CP - mostrar todos os contatos da agenda de contatos pessoais
template <typename T, int MAX>
void getAllContacts(Agenda<ContatoPessoal<T>, MAX>const  &agenda) {
    int sizeContatos = agenda.quantidade;
    for (int i = 0; i < sizeContatos; i++) { //loop externo para percorrer a agenda
        cout << "--------------------------------------" << endl;
        cout << "ID do contato: " << agenda.contatos[i].ID << endl;
        cout << "Nome do contato: " << agenda.contatos[i].nome << endl;
        cout << "CPF do contato: " << agenda.contatos[i].CPF << endl;
        cout << "Celular do contato: " << agenda.contatos[i].cel << endl;
        cout << "--------------------------------------" << endl;
    }
}

//5ª FUNÇÃO (void) CC - mostrar todos os contatos da agenda de contatos comerciais
template <typename T, int MAX>
void getAllContacts(Agenda<ContatoComercial<T>, MAX>const  &agenda) {
    int sizeContatos = agenda.quantidade;
    for (int i = 0; i < sizeContatos; i++) { //loop externo para percorrer a agenda
        cout << "--------------------------------------" << endl;
        cout << "ID do contato: " << agenda.contatos[i].ID << endl;
        cout << "Nome da empresa: " << agenda.contatos[i].empresa << endl;
        cout << "CNPJ do contato: " << agenda.contatos[i].CNPJ << endl;
        cout << "Telefone do contato: " << agenda.contatos[i].tel << endl;
        cout << "--------------------------------------" << endl;
    }
}

//1ª FUNÇÃO (booleana) CP - comparar dois contatos pessoais
template <typename T>
bool operator > (ContatoPessoal<T> contatoUm, ContatoPessoal<T> contatoDois) {
    //sobrecarga do operador '>' para comparar dois contatos pessoais com base no nome

    if(contatoUm.nome > contatoDois.nome) { //compara os nomes dos dois contatos
        return true; //nome do primeiro contato for maior que o do segundo
    }
    return false; //contrário
}

//1ª FUNÇÃO (booleana) CC - comparar dois contatos comerciais
template <typename T>
bool operator > (ContatoComercial<T> contatoUm, ContatoComercial<T> contatoDois) {
    //sobrecarga do operador '>' para comparar dois contatos comerciais com base no nome da empresa

    if(contatoUm.empresa > contatoDois.empresa) { //compara os nomes das empresas dos dois contatos
        return true; //nome da empresa do primeiro contato for maior que o do segundo
    }
    return false; //contrário
}

//FUNÇÃO (void) MENU - exibir o menu de escolha entre contatos pessoais e comerciais
void agendaPessoalOuComercial() {
    cout << "Qual agenda você gostaria de realizar a operação?" << endl;
    cout << "1. Agenda Pessoal" << endl;
    cout << "2. Agenda Comercial" << endl;
    cout << "Digite sua opção: ";
}

//FUNÇÃO (main) PRINCIPAL
int main() {
    //inicializa o sistema
    (void)system(LIMPAR_TELA);
    AJUSTAR_ENCODING();

    //define o tamanho máximo das agendas
    const int MAX_AGENDA_PESSOAL = 999;
    const int MAX_AGENDA_COMERCIAL = 999;

    //cria agendas para contatos pessoais e comerciais
    // O tipo era "int", e int vai só até 2.147.483.647. Um CPF tem 11 dígitos
    // (ex.: 123.456.789-01) e um celular também (11 99999-8888): os dois
    // estouravam o limite, a leitura falhava e o programa perdia tudo o que
    // vinha depois. "long long" guarda até 19 dígitos e resolve isso.
    Agenda <ContatoPessoal<long long>, MAX_AGENDA_PESSOAL> agendaPessoal;
    Agenda <ContatoComercial<long long>, MAX_AGENDA_COMERCIAL> agendaComercial;

    //variáveis para controle do programa
    int opt = 0;
    bool isRunning = true;

    //loop principal do programa
    while(isRunning) {
        //exibe o menu de opções
        cout << endl;
        cout << "-------------------------------" << endl;
        cout << "O que você gostaria de fazer?" << endl;
        cout << "1. Inserir um novo contato na agenda" << endl;
        cout << "2. Remover contato na agenda" << endl;
        cout << "3. Pesquisar um contato na agenda" << endl;
        cout << "4. Ordenar a agenda por nome" << endl;
        cout << "5. Mostrar todos os contatos da agenda" << endl;
        cout << "6. SAIR" << endl;
        cout << "-------------------------------" << endl;
        cin >> opt;
        if(cin.fail()) break; //entrada encerrada: sai em vez de repetir para sempre

    switch(opt) { //menu de opções para gerenciar contatos
    case 1:
        //adicionar contato
        agendaPessoalOuComercial(); //exibe menu para escolher entre agenda pessoal ou comercial
        cin >> opt;
        if(cin.fail()) break; //entrada encerrada
        (void)system(LIMPAR_TELA); //limpa a tela

        //adiciona contato na agenda escolhida
        if(opt == 1) addContact(agendaPessoal); //pessoal
        if(opt == 2) addContact(agendaComercial); //comercial
        break;

    case 2:
        //remover contato
        agendaPessoalOuComercial(); //exibe menu para escolher entre agenda pessoal ou comercial
        cin >> opt;
        if(cin.fail()) break; //entrada encerrada
        (void)system(LIMPAR_TELA); //limpa a tela

        //remove contato da agenda escolhida
        if(opt == 1) removeContact(agendaPessoal); //pessoal
        if(opt == 2) removeContact(agendaComercial); //comercial
        break;

    case 3:
        //buscar contato
        agendaPessoalOuComercial(); //exibe menu para escolher entre agenda pessoal ou comercial
        cin >> opt;
        if(cin.fail()) break; //entrada encerrada
        (void)system(LIMPAR_TELA); //limpa a tela

        //busca contato na agenda escolhida
        if(opt == 1) getContact(agendaPessoal); //pessoal
        if(opt == 2) getContact(agendaComercial); //comercial
        break;

    case 4:
        //ordenar agenda
        agendaPessoalOuComercial(); //exibe menu para escolher entre agenda pessoal ou comercial
        cin >> opt; // Lê a escolha do usuário
        if(cin.fail()) break; //entrada encerrada
        (void)system(LIMPAR_TELA); //limpa a tela

        //ordena agenda escolhida
        if(opt == 1) ordenarAgenda(agendaPessoal); //pessoal
        if(opt == 2) ordenarAgenda(agendaComercial); //comercial
        break;

    case 5:
        //exibir todos os contatos
        agendaPessoalOuComercial(); //exibe menu para escolher entre agenda pessoal ou comercial
        cin >> opt;
        if(cin.fail()) break; //entrada encerrada
        (void)system(LIMPAR_TELA); //limpa a tela

        //exibe todos os contatos da agenda escolhida
        if(opt == 1) getAllContacts(agendaPessoal); //pessoal
        if(opt == 2) getAllContacts(agendaComercial); //comercial
        break;

    case 6:
        //sair do programa
        isRunning = false; //define a variável para sair do loop
        break;
}
    }

    //libera a memória alocada referente ao contato das duas agendas
    delete[] agendaPessoal.contatos;
    delete[] agendaComercial.contatos;

    return 0;
}
