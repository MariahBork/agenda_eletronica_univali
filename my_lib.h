#ifndef MY_LIB 
#define MY_LIB
#include <iostream> 
#include <string> 
using namespace std;

//1ª STRUCT - armazenar dados de contatos pessoais
template<typename T>
struct ContatoPessoal {
    T ID; //identificação
    T CPF; //CPF 
    T cel; //número de celular 
    string nome; //nome 
};

//2ª STRUCUT - armazenar dados de contatos comerciais
template<typename T>
struct ContatoComercial {
    T ID; //identificação 
    T CNPJ; //CNPJ 
    T tel; //telefone comercial 
    string empresa; //nome da empresa 
};

//STRUCT BASE - estrutura base (informada no trabalho) para a agenda
template<typename T, int MAX>
struct Agenda {
    T* contatos = new T[MAX]; //array dinâmico para armazenar os contatos
    int quantidade = 0; //contador de contatos na agenda
};

//FUNÇÕES CP - manipulação de contatos pessoais
template <typename T, int MAX>
void addContact(Agenda<ContatoPessoal<T>, MAX> &agenda); //adicionar contato pessoal

template <typename T, int MAX>
void removeContact(Agenda<ContatoPessoal<T>, MAX> &agenda); //remover contato pessoal

template <typename T, int MAX>
void getContact(Agenda<ContatoPessoal<T>, MAX>const &agenda); //obter contato pessoal

template <typename T, int MAX>
void ordenarAgenda(Agenda<ContatoPessoal<T>, MAX> &agenda); //ordenar agenda de contatos pessoais

template <typename T, int MAX>
void getAllContacts(Agenda<ContatoPessoal<T>, MAX>const &agenda); //obter todos os contatos pessoais

//FUNÇÕES CC - manipulação de contatos comerciais
template <typename T, int MAX>
void addContact(Agenda<ContatoComercial<T>, MAX> &agenda); //adicionar contato comercial

template <typename T, int MAX>
void removeContact(Agenda<ContatoComercial<T>, MAX> &agenda); //remover contato comercial

template <typename T, int MAX>
void getContact(Agenda<ContatoComercial<T>, MAX>const &agenda); //obter contato comercial

template <typename T, int MAX>
void ordenarAgenda(Agenda<ContatoComercial<T>, MAX> &agenda); //ordenar agenda de contatos comerciais

template <typename T, int MAX>
void getAllContacts(Agenda<ContatoComercial<T>, MAX>const &agenda); //obter todos os contatos comerciais

#endif 