#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>

#define TAM_NOME 60
#define NORMAL 0
#define ATENCAO 1
#define CRITICA 2

typedef struct {
    float tempo;
    float rpm;
    float temperatura;
    float vibracao;
} Amostra;

typedef struct {
    char maquina[TAM_NOME];
    float rpmNominal;
    float tempLimite;
    float vibLimite;
    int quantidade;
    Amostra *amostras;
} Ensaio;

typedef struct {
    float medias[3];
    float extremos[3][2];
    int contagem[3];
} Resumo;

int carregarEnsaio(const char *nomeArquivo, Ensaio *ensaio);
int classificarAmostra(const Amostra *a, const Ensaio *ensaio);
void calcularResumo(const Ensaio *ensaio, Resumo *resumo);
void mostrarResumo(const Ensaio *ensaio, const Resumo *resumo);
void listarAmostrasPorEstado(const Ensaio *ensaio, int estado);
int gerarRelatorio(const char *nomeArquivo, const Ensaio *ensaio, const Resumo *resumo);
void liberarEnsaio(Ensaio *ensaio);

int main(void) {
    int opcao; // opcao guarda a escolha de vizualização do user
    Ensaio ensaio = {0};
    Resumo resumo = {0};

    char nome_arquivo[TAM_NOME];

    do{
        
        printf("Digite o nome do arquivo: ");
        fgets(nome_arquivo, sizeof(nome_arquivo), stdin);
        nome_arquivo[strcspn(nome_arquivo, "\n")] = '\0';
                
        if (nome_arquivo[0] == '\0'){
            printf("\nNome vazio, tente novamente...\n");
        }
        else {
            printf("\n\nCarregando arquivo...\n\n");
            if (carregarEnsaio(nome_arquivo, &ensaio) == 0){
                printf("\nNao foi possivel carregar arquivo %s. Verifique o nome e o formato por gentileza\n", nome_arquivo);
            }
        }
    }while(ensaio.amostras == NULL);
    
    printf("\n\nArquivo carregado com sucesso!\t:)\n\n");
    
    do{

        printf("\n\n==========================================================\n");
        printf("                              MENU                        \n");
        printf("==========================================================\n");
        printf("           DIGITE A OPCAO QUE DESEJA VIZUALIZAR:          \n");
        printf("1  -  Mostrar o resumo do ensaio.\n");
        printf("2  -  Listar as amostras classificadas como ATENCAO.\n");
        printf("3  -  Listar as amostras classificadas como CRITICA.\n");
        printf("4  -  Gerar o arquivo relatorio.txt.\n");
        printf("0  -  Encerrar o programa.\n");
        printf("==========================================================\n\n\n"); // Menu com switch
        printf("Digite a opcao desejada: ");
        
        scanf("%d", &opcao);
        
        switch (opcao){
            case 1:
                calcularResumo(&ensaio, &resumo);
                printf("Mostrando resumo...\n");
                mostrarResumo(&ensaio, &resumo);
                break;
            case 2:
                printf("Listando amostras ATENCAO...\n");
                listarAmostrasPorEstado(&ensaio, ATENCAO);
                break;
            case 3: 
                printf("Listando amostras CRITICA...\n");
                listarAmostrasPorEstado(&ensaio, CRITICA);
                break;
            case 4: 
                printf("Gerando relatorio...\n");
                gerarRelatorio("relatorio.txt", &ensaio, &resumo);
                break;
            case 0: 
                printf("\nFinalizando programa...\n");
                break;
            default: 
                printf("\nSelecione uma opcao valida\n");
        }
    }while (opcao != 0);    
    
    liberarEnsaio(&ensaio);

    return 0;
}

int carregarEnsaio(const char *nomeArquivo, Ensaio *ensaio){
    //abertura arquivo
    FILE *arquivo;

    arquivo = fopen (nomeArquivo, "r");

    if (arquivo == NULL){
        return 0;    
    }
    
    //faz leitura dos dados somente do ensaio
    if (fscanf(arquivo, "%s %f %f %f %d", 
        ensaio->maquina,
        &ensaio->rpmNominal, 
        &ensaio->tempLimite, 
        &ensaio->vibLimite,
        &ensaio->quantidade) != 5 || ensaio->quantidade <= 0) {
        ensaio->quantidade = 0;
        fclose(arquivo);
        return 0;
    }
    //uso malloc para criar vetor com número de quantidade das amostras
    ensaio->amostras = malloc((size_t)ensaio->quantidade * sizeof(Amostra));

    if (ensaio->amostras == NULL){
        fclose(arquivo);
        return 0; 
    }
    //leitura de todos os campos da amostra
    for (int i = 0; i < ensaio->quantidade; i++) {
        if (fscanf(arquivo, "%f %f %f %f", 
            &ensaio->amostras[i].tempo,
            &ensaio->amostras[i].rpm,
            &ensaio->amostras[i].temperatura,
            &ensaio->amostras[i].vibracao) != 4) {
                free(ensaio->amostras); //se der erro na leitura, ele libera memória
                ensaio->amostras = NULL; //não aponta para nada, por segurança
                ensaio->quantidade = 0; //zera quantidade, pq a leitura foi "apagada"
                fclose(arquivo);
                return 0;
            }
        
    }

    fclose(arquivo);
    return 1;

}
int classificarAmostra(const Amostra *amostra, const Ensaio *ensaio){
    float rot = 0.0f;
    float temp;
    float vib;

    rot = ((amostra->rpm - ensaio->rpmNominal) / ensaio->rpmNominal) * 100;  //calcula o desvio de rotação.
    temp = 0.9 * (ensaio->tempLimite); //adiquirindo valores para as comparações de 90% da temperatura limite
    vib = 0.8 * (ensaio ->vibLimite);  // 80% da vibração limite

        if(amostra-> temperatura >= ensaio-> tempLimite || amostra ->vibracao >= ensaio->vibLimite || rot >= 10 || rot <= -10){
            return CRITICA; 
        }
        else if (amostra->temperatura >= temp || amostra->vibracao >= vib || rot >= 5 || rot <= -5){
            return ATENCAO;
        }
        else   {
            return NORMAL;
        }
        
} // Comparando os dados que estão na struct amostra com os dados da struct ensaio

void calcularResumo(const Ensaio *ensaio, Resumo *resumo){
    
    if(ensaio == NULL || ensaio->quantidade <= 0 || resumo == NULL || ensaio->amostras == NULL){
        printf("Não é possível gerar resumo.");
        return;
    }//Averiguando se a quantidade for negativa ou nula

    resumo->extremos[0][0] = ensaio->amostras[0].rpm;
    resumo->extremos[0][1] = ensaio->amostras[0].rpm;
    resumo->extremos[1][0] = ensaio->amostras[0].temperatura;
    resumo->extremos[1][1] = ensaio->amostras[0].temperatura;
    resumo->extremos[2][0] = ensaio->amostras[0].vibracao;
    resumo->extremos[2][1] = ensaio->amostras[0].vibracao;
    
    //fazendo comparações
    for(int i = 0; i < ensaio->quantidade; i++){ 
        int classe = classificarAmostra(&ensaio->amostras[i], ensaio);
        
        resumo->medias[0] += ensaio->amostras[i].rpm;
        resumo->medias[1] += ensaio->amostras[i].temperatura;
        resumo->medias[2] += ensaio->amostras[i].vibracao;

        if (ensaio->amostras[i].rpm < resumo->extremos[0][0]){
            resumo->extremos[0][0] = ensaio->amostras[i].rpm; 
        }
        
        if (ensaio->amostras[i].rpm > resumo->extremos[0][1]){
            resumo->extremos[0][1] = ensaio->amostras[i].rpm; 
        }
        
        if (ensaio->amostras[i].temperatura < resumo->extremos[1][0]){
            resumo->extremos[1][0] = ensaio->amostras[i].temperatura; 
        }
        
        if (ensaio->amostras[i].temperatura > resumo->extremos[1][1]){
            resumo->extremos[1][1] = ensaio->amostras[i].temperatura; 
        }
        
        if (ensaio->amostras[i].vibracao < resumo->extremos[2][0]){
            resumo->extremos[2][0] = ensaio->amostras[i].vibracao; 
        }
        
        if (ensaio->amostras[i].vibracao > resumo->extremos[2][1]){
            resumo->extremos[2][1] = ensaio->amostras[i].vibracao; 
        }

        if (classe == NORMAL || classe == ATENCAO || classe == CRITICA) {
            resumo->contagem[classe]++;
        }
    }
    
    resumo->medias[0] /= (float)ensaio->quantidade;
    resumo->medias[1] /= (float)ensaio->quantidade;
    resumo->medias[2] /= (float)ensaio->quantidade;

}
void mostrarResumo(const Ensaio *ensaio, const Resumo *resumo){
    printf("===== Resumo do ensaio %s =====\n\n", ensaio->maquina);

    // imprime o nome da máquina a ser mostrado

    printf("     MEDIAS \n");
    printf("    Rotacao: %10.2f\n", resumo->medias[0]);
    printf("Temperatura: %10.2f\n", resumo->medias[1]);
    printf("   Vibracao: %10.2f\n\n", resumo->medias[2]); 
    
    // Imprime as médias.

    printf("                    EXTREMOS\n");
    printf("             %10s     ||    %10s\n", "Minimo:", "Maximo:");
    printf("Rotacao:     %10.2f     ||    %10.2f\n", resumo->extremos[0][0], resumo->extremos[0][1]);
    printf("Temperatura: %10.2f     ||    %10.2f\n", resumo->extremos[1][0], resumo->extremos[1][1]);
    printf("Vibracao:    %10.2f     ||    %10.2f\n\n", resumo->extremos[2][0], resumo->extremos[2][1]); 

    // imprime os máximos e mínimos das grandezas.
    // Nesta parte eu usei alguns comandos puramente por estética.

    printf("CONTAGEM\n");
    printf("  Normal: %3d\n", resumo->contagem[0]);
    printf(" Atencao: %3d\n", resumo->contagem[1]);
    printf(" Critico: %3d\n", resumo->contagem[2]);
}
void listarAmostrasPorEstado(const Ensaio *ensaio, int estado){
    if (ensaio == NULL || ensaio->amostras == NULL || ensaio->quantidade <= 0) {
        printf("\nNao da para carregar nada!\n");
        return;
    } //verificação se tá tudo alocado

    int auxiliar = 0;

    printf("\n\n\t\tCLASSIFICANDO AMOSTRAS");

    if (estado == ATENCAO){
        printf(" ATENCAO\n\n");
    }
    else {
        printf("CRITICAS\n\n");
    }

    for (int i = 0; i < ensaio->quantidade; i++) {
        if (classificarAmostra(&ensaio->amostras[i], ensaio) == estado){
            printf("\nAmostra: %d\tTempo %.2f\nRMP: %.2f\tTemp: %.2f\nVib: %.2f\n",
                    i+1,
                    ensaio->amostras[i].tempo,
                    ensaio->amostras[i].rpm,
                    ensaio->amostras[i].temperatura,
                    ensaio->amostras[i].vibracao);   
                    auxiliar++;
                }   
    }

    if (auxiliar == 0){
        printf("\nNao foram encontradas nenhuma amostra nesse estado!\n");
    }
}

int gerarRelatorio(const char *nomeArquivo, const Ensaio *ensaio, const Resumo *resumo){

    if (ensaio == NULL || resumo == NULL || ensaio->amostras == NULL || ensaio->quantidade <= 0){
        printf("\nFaltam dados para relatorio, erro!\n");
        return;
        // teste caso não haja dados associados aas variáveis.
    }

    FILE *arq = fopen(nomeArquivo, "w");
    //abrindo o arquivo para escrita e apagando oq havia dentro.

    if (arq == NULL) {
        printf("\nErro de abertura arq...\n");
        return;
        //teste de segurança caso o arquivo não abra, evitando problemas.
    }

    float percentual = ((float)resumo->contagem[CRITICA] / (float)ensaio->quantidade) * 100.0f;
    //cálculo percentual de máquinas em estado crítico. 

    fprintf(arq, "RELATORIO DE CONDICAO DA MAQUINA\n");
    fprintf(arq, "Maquina: %s\n", ensaio->maquina);
    fprintf(arq, "Numero de amostras: %d\n", ensaio->quantidade);
    fprintf(arq, "Limites: RPM nominal = %.2f; temperatura = %.2f; vibracao = %.2f\n\n", ensaio->rpmNominal, ensaio->tempLimite, ensaio->vibLimite);
    //apresentando os dados da máquina.

    fprintf(arq, "MEDIAS\n");
    fprintf(arq, "RPM: %.2f\n", resumo->medias[0]);
    fprintf(arq, "Temperatura: %.2f\n", resumo->medias[1]);
    fprintf(arq, "Vibracao: %.2f\n\n", resumo->medias[2]);
    //apresentando os valores das médias calculado na função calcular_resumo.

    fprintf(arq, "EXTREMOS (minimo / maximo)\n");
    fprintf(arq, "RPM: %.2f / %.2f\n", resumo->extremos[0][0], resumo->extremos[0][1]);
    fprintf(arq, "Temperatura: %.2f / %.2f\n", resumo->extremos[1][0], resumo->extremos[1][1]);
    fprintf(arq, "Vibracao: %.2f / %.2f\n\n", resumo->extremos[2][0], resumo->extremos[2][1]);
    //apresentando os valores máximos e minimos de cada variável.

    fprintf(arq, "CLASSIFICACAO\n");
    fprintf(arq, "NORMAL: %d\n", resumo->contagem[NORMAL]);
    fprintf(arq, "ATENCAO: %d\n", resumo->contagem[ATENCAO]);
    fprintf(arq, "CRITICA: %d\n", resumo->contagem[CRITICA]);
    fprintf(arq, "Percentual de amostras criticas: %.2f%%\n", percentual);
    //apresentando a quantidade de ensaios em cada situação.

    fclose(arq);
    printf("Relatorio gerado em '%s'.\n", nomeArquivo);
    //fechando o arquivo.
}

void liberarEnsaio(Ensaio *ensaio){
    if (ensaio == NULL) {
        return;
        //verificando se possui dados no ensaio.
    }

    free(ensaio->amostras);
    ensaio->amostras = NULL;
    ensaio->quantidade = 0;
    //liberando a mémoria alocada no começo do código.

    printf("\n\nMemoria liberada com sucesso :)\n\n");
}