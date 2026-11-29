#ifndef TABELAHASH_H_INCLUDED
#define TABELAHASH_H_INCLUDED
#include "ArvoreBinaria.h"
#define A (0.618)
#define M 47

typedef struct incidente Incidente;
typedef struct noArvore NoArv;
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
    Lista *IL;
}DadosEqui;

typedef struct equipamento{
    DadosEqui dados;
    struct equipamento *prox;
}Equipamento;

struct arvore* RemovInci(Arv *a, int numID, Equipamento *E[]);
void ImprimirInci (Arv *a, int numID);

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

void liberaTabela (Equipamento* E[]){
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

void ImprimeLista(Lista *l, Arv *a){
    printf("\n\nImprimir Lista Incidentes");
    NoLista* aux;
    aux = l->inicio;
    if (aux==NULL){
        printf("\nA lista está vazia\n");

    }else{
        while(aux != NULL){
            ImprimirInci(a, aux->ID);
            printf("\n");
            aux = aux->prox;
        }
    }
}

void ImprimePorCod (DadosEqui infos, Arv *a){
 printf("\nImprime dados do Equipamento");
 printf("\nCódigo do Equipamento: %d", infos.CodEqui);
 printf("\nNome do Equipamento: %s", infos.NomeEqui);
 ImprimeLista(infos.IL, a);
}

void ImprimeEqui (Equipamento *E[], int cod, Arv *a){
    int chave = CalculaChave(cod);
    Equipamento *aux = E[chave];
    while(aux != NULL){
        if(aux->dados.CodEqui == cod){
            ImprimePorCod(aux->dados, a);
        }
        aux = aux->prox;
    }
}

int ExisteEqui (Equipamento *E[], int chave, int cod){
    Equipamento *aux = E[chave];
    while(aux != NULL){
        if(aux->dados.CodEqui == cod){
            printf("\nExiste um equipamento com esse código\n");
            return 0;
        }
        aux = aux->prox;
    }
    printf("\nCódigo não está associado a nenhum equipamento\n");
    return 1;
}

void InserirInciEqui(Equipamento *E[], int codEqui, int codInci, Arv *a){
    int chave = CalculaChave(codEqui);
    Equipamento *colocador = E[chave];
    while(colocador!=NULL){
        if(colocador->dados.CodEqui == codEqui){
           ColocaInciEqui(colocador->dados.IL, codInci);
        }
        colocador = colocador->prox;
    }
    ImprimeEqui(E, codEqui, a);
}

void ApagaInciEqui(Equipamento *E[], int codEqui, int codInci){
    int chave = CalculaChave(codEqui);
    Equipamento *aux = E[chave];
    while(aux!=NULL && aux->dados.CodEqui != codEqui){
        aux = aux->prox;
    }
    if(aux!=NULL && aux->dados.CodEqui == codEqui){
        TiraInciEqui(aux->dados.IL, codInci);
    }
}

void ListaRemo (Lista* l, Arv *a, Equipamento *H[]){
    while(l->inicio!=NULL){
        RemovInci(a, l->inicio->ID, H);
    }
    free(l);
}

int RemoveEqui(Equipamento *tab[],int chave, int cod, Arv *a){
    Equipamento *p = tab[chave];
    Equipamento *ant = NULL;

    while(p != NULL && p->dados.CodEqui != cod){
        ant = p;
        p = p->prox;
    }

    if(p == NULL){
        return 0;
    }
    ListaRemo(p->dados.IL, a, tab);
    if(ant  == NULL){
        tab[chave] = p->prox;
    } else {
        ant->prox = p->prox;
    }
    free(p);
    return 1;
}

#endif // TABELAHASH_H_INCLUDED
