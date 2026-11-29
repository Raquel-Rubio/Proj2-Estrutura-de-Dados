#ifndef TABELAHASH_H_INCLUDED
#define TABELAHASH_H_INCLUDED
#include "ArvoreBinaria.h"
#define A (0.618)
#define M 47

typedef struct incidente Incidente;
typedef struct arvore Arv;

typedef struct noLista{
    int ID;
    struct noLista *prox;
}NoLista;

typedef struct lista{
    NoLista *inicio;
}Lista;

typedef struct dadosEqui{
    int CodEqui;
    char NomeEqui[11];
    Lista *IL; //lista de incidentes
}DadosEqui;

typedef struct equipamento{
    DadosEqui dados;
    struct equipamento *prox;
}Equipamento;

struct arvore* RemovInci(Arv *a, int numID, Equipamento *E[]);
//Função Hash - MULTIPLICAÇÃO

//   47*((codEqui * 0,618)%1) -> achar o menor inteiro do valor obtido
int CalculaChave (int cod){

    float chave = (cod*0.618);
    chave = fmodf(chave, 1);
    chave = chave * 47;

    return (int)chave;
}

Lista* CriaLista(){
     Lista *l;
     l=(Lista*)malloc(sizeof(Lista));
     l->inicio = NULL;
   return l;
}

void TiraInciEqui(Lista *l, int codigoInci){
    NoLista *aux = l->inicio;
    NoLista *anterior = NULL;
    while(aux!=NULL && aux->ID != codigoInci){
        anterior = aux;
        aux = aux->prox;
    }
    if(anterior == NULL){
        l->inicio = aux->prox;
    } else {
        anterior->prox = aux->prox;
    }
    printf("\nFim do TiraInciEqui");
    free(aux);
}

int HashVazia(Equipamento *E[]){
    for(int i=0; i<M; i++){
        if(E[i] != NULL){
            return 0;
        }
    }
    return 1;
}

void liberaLista (Lista* l){
    NoLista *aux;
    while(l->inicio!=NULL){
        aux = l->inicio;
        l->inicio = l->inicio->prox;
        free(aux);
    }
    free(l);
}

void liberaTabela (Equipamento* E[]){ //livera tabela e a lista de incidentes dentro de cada equi
    Equipamento *aux;
    for(int i=0; i<M; i++){
        while(E[i]!=NULL){
            aux = E[i];
            liberaLista(E[i]->dados.IL);
            E[i] = E[i]->prox;
            free(aux);
        }
    }
}

void ColocaInciEqui (Lista *Lis, int codInci){
    NoLista *novo = (NoLista*)malloc(sizeof(NoLista));
    novo->ID = codInci;
    novo->prox = NULL;
    if(Lis->inicio==NULL){
        Lis->inicio=novo;
    }else{
        NoLista *auxColoca = Lis->inicio;
        while(auxColoca->prox != NULL){
                printf("\nAndou 1 pra frente");
            auxColoca = auxColoca->prox;
        }
        auxColoca->prox=novo;
    }
}


void inserirEqui (Equipamento *tabela[], int chave, DadosEqui infos){
    Equipamento *novo = (Equipamento*)malloc(sizeof(Equipamento));
    novo->dados = infos;
    novo->dados.IL = CriaLista();
    novo->prox = NULL;

    if(tabela[chave] == NULL){
        tabela[chave] = novo;
    }
    else{
        Equipamento *aux = tabela[chave];
        while(aux->prox!= NULL){
            aux = aux->prox;
        }
        aux->prox=novo;
    }
}

void ImprimeLista(Lista *l){
    printf("\n\nImprimir Lista Incidentes\n");
    NoLista* aux;
    aux = l->inicio;
    if (aux==NULL){
        printf("\nA lista está vazia\n");

    }else{
        while(aux != NULL){
            printf("\nID do Incidente: %d", aux->ID);
            aux = aux->prox;
        }
    }
}

void ImprimePorCod (DadosEqui infos){
 printf("\n\nImprime dados do Equipamento");
 printf("\nCódigo do Equipamento: %d", infos.CodEqui);
 printf("\nNome do Equipamento: %s", infos.NomeEqui);
 ImprimeLista(infos.IL);
}

void ImprimeEqui (Equipamento *E[], int cod){
    int chave = CalculaChave(cod);
    Equipamento *aux = E[chave];
    while(aux != NULL){
        if(aux->dados.CodEqui == cod){
            ImprimePorCod(aux->dados);
        }
        aux = aux->prox;
    }
}

int ExisteEqui (Equipamento *E[], int chave, int cod){
    Equipamento *aux = E[chave];
    while(aux != NULL){
        if(aux->dados.CodEqui == cod){
            printf("\nExiste um equipamento com esse código\n");
            ImprimePorCod(aux->dados);
            return 0;
        }
        aux = aux->prox;
    }
    printf("\nNão existe um equipamento com esse código\n");
    return 1;
}

void InserirInciEqui(Equipamento *E[], int codEqui, int codInci){
    printf("\nentrou no InserirINCIEqui");
    int chave = CalculaChave(codEqui);
    Equipamento *colocador = E[chave];
    printf("\nCalculou chave %d, e achou o lugar na tabela", chave);
    while(colocador!=NULL){
            printf("\nEntrou no while do colocador");
        if(colocador->dados.CodEqui == codEqui){
           ColocaInciEqui(colocador->dados.IL, codInci);
        }
        colocador = colocador->prox;
    }
    printf("\nVoltou para o inserir incidente equi");
    ImprimeEqui(E, codEqui);
}

void ApagaInciEqui(Equipamento *E[], int codEqui, int codInci){
    int chave = CalculaChave(codEqui);
    Equipamento *aux = E[chave];
    printf("\nDentro do ApagaInciEqui, fora do while");
    while(aux!=NULL && aux->dados.CodEqui != codEqui){
        aux = aux->prox;
    }
    if(aux->dados.CodEqui == codEqui){
        printf("\nLogo em cima do TiraInciEqui");
        TiraInciEqui(aux->dados.IL, codInci);
    }
}

void ListaRemo (Lista* l, Arv *a, Equipamento *H[]){
    NoLista *aux;
    while(l->inicio!=NULL){
        aux = l->inicio;
        l->inicio = l->inicio->prox;
        printf("\nDentro do while do listaRemo");
        a = RemovInci(a, aux->ID, H);
    }
    free(l);
}

int RemoveEqui(Equipamento *tab[],int chave, int cod, Arv *a){
    Equipamento *p = tab[chave];
    Equipamento *ant = NULL;

    printf("\nLogo antes de entrar no ListaRemo");
    ListaRemo(tab[chave]->dados.IL, a, tab);

    while(p != NULL && p->dados.CodEqui != cod){
        ant = p;
        p = p->prox;
    }
    if(p == NULL){
        return 0;
    }
    if(ant  == NULL){
        tab[chave] = p->prox;
    } else {
        ant->prox = p->prox;
    }
    free(p);
    return 1;
}

#endif // TABELAHASH_H_INCLUDED
