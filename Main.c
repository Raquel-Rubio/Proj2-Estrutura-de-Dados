#include<stdio.h>
#include<stdlib.h>
#include<string.h>
#include <conio.h>
#include <ctype.h>
#include<windows.h>
#include<math.h>
#include "ArvoreBinaria.h"
#include "TabelaHash.h"
#include "Extra.h"

int main(){
    SetConsoleOutputCP(CP_UTF8);

    int loop = 1, seletor;

    Equipamento *Hash[47] = {NULL};
    Arv* Arvore = CriaArv();

    while(loop != 0) {
        printf("\n\tSistema de Cadastro de Manutenção\n\n");

        printf("Escolha o procedimento:\n\t");
        printf("1 - Cadastrar equipamento\n\t");
        printf("2 - Registrar incidente\n\t");
        printf("3 - Consultar Equipamento e seus Incidentes\n\t");
        printf("4 - Listar todos os Incidentes\n\t");
        printf("5 - Excluir um Incidente\n\t");
        printf("6 - Excluir um Equipamento\n\t");
        printf("0 - Finalizar\n\n\t");


        seletor = PegarInteiros();
        limpando_buffer();

            switch(seletor){

            case 0:
                system("cls");
                printf("\n\n\tObrigado por usar nosso sistema\n\n");
                liberaArv(Arvore, Hash);
                liberaTabela(Hash);
                loop = 0;
                break;

            case 1:
                system("cls");
                printf("\nCadastrar Equipamento\n\n");

                Equipamento *aux = (Equipamento*)malloc(sizeof(Equipamento));
                int extra,chave, i;
                char h;

                do{
                extra = VerificaID();
                chave = CalculaChave(extra);
                }while(!ExisteEqui(Hash, chave, extra));
                aux->dados.CodEqui = extra;

                printf("\nInsira o Nome do Equipamento:   ");
                for(i=0; i<10; ){
                    h = PegarCaracter(1);
                    if(h=='\0'){
                        break;
                    }
                    aux->dados.NomeEqui[i] = h;
                    i++;
                }
                for(; i<11; i++){
                    aux->dados.NomeEqui[i] = '\0';
                }
                inserirEqui(Hash, chave, aux->dados);
                printf("\n");
                ImprimeEqui(Hash, extra);
                free(aux);

                printf("\n");
                system("pause");
                system("cls");
                break;

            case 2:
                system("cls");
                printf("\nRegistrar Incidentes\n");
                int caso2, temp2, chave2;
                if(HashVazia(Hash)){
                    printf("Não existem Equipamentos registrados nesse sistema\n");
                    system("pause");
                    system("cls");
                    break;
                }
                NoArv *aux2 = (NoArv*)malloc(sizeof(NoArv));
                printf("\nÉ necessário o Código do Equipamento relacionado ao Incidente");
                do{
                caso2 = VerificaID();
                chave2 = CalculaChave(caso2);
                }while(ExisteEqui(Hash, chave2, caso2));
                aux2->info.CodEqui = caso2;

                do{
                    temp2 = VerificaNumIdem();
                }while(ExisteInci(Arvore->raiz, temp2));
                aux2->info.NumIden = temp2;

                aux2->info.Grave = VerificaPriori();

                InsereInci(Arvore, aux2->info);
                ImprimirFolha(aux2->info);
                InserirInciEqui(Hash, caso2, temp2);

                free(aux2);
                printf("\n\n");
                system("pause");
                system("cls");
                break;

            case 3:
                system("cls");
                printf("\nConsultar um Equipamento");

                int cod, chave3;
                if(HashVazia(Hash)){
                    printf("\nNão existem Equipamentos registrados nesse sistema");
                    system("pause");
                    system("cls");
                    break;
                }
                printf("\nInforme o código do Equipamento: ");
                do{
                cod = VerificaID();
                chave3 = CalculaChave(cod);
                }while(ExisteEqui(Hash, chave3, cod));

                ImprInciEqui(Hash, cod, Arvore->raiz);

                printf("\n");
                system("pause");
                system("cls");
                break;

            case 4:
                system("cls");
                printf("\nImprimir todos os incidentes em ordem crescente\n");
                ImprimirArv(Arvore->raiz);
                printf("\n\n");
                system("pause");
                system("cls");
                break;

            case 5:
                system("cls");
                if(ArvVazia(Arvore)){
                    printf("\nNão existem Incidentes registrados nesse sistema\n");
                    system("pause");
                    system("cls");
                    break;
                }
                printf("\nApagar um incidente");
                int InciID;

                do{
                    InciID = VerificaNumIdem();
                }while(!ExisteInci(Arvore->raiz, InciID));

                Arvore = RemovInci(Arvore, InciID, Hash);



                system("pause");
                system("cls");
                break;

            case 6:
                system("cls");
                if(HashVazia(Hash)){
                    printf("\nNão existem Equipamentos registrados nesse sistema\n");
                    system("pause");
                    system("cls");
                    break;
                }
                int chave6, caso6;
                do{
                caso6 = VerificaID();
                chave6 = CalculaChave(caso6);
                }while(ExisteEqui(Hash, chave6, caso6));

                RemoveEqui(Hash, chave6, caso6, Arvore);
                printf("\n");
                system("pause");
                system("cls");
                break;
            }

    }

    return 0;
}
