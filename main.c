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
int gerarRelatorio(const char *nomeArquivo, const Ensaio *ensaio,
                   const Resumo *resumo);
void liberarEnsaio(Ensaio *ensaio);

int main(void) {
    int opcao; // opcao guarda a escolha de vizualização do user
    Ensaio ensaio = {0};
    Resumo resumo = {0};

    char nome_arquivo[TAM_NOME] = "maquina.txt"; 

    carregarEnsaio(nome_arquivo, &ensaio);

    printf("==========================================================");
    printf("                              MENU                        ");
    printf("==========================================================");
    printf("           DIGITE A OPCAO QUE DESEJA VIZUALIZAR:          ");
    printf("1  -  Mostrar o resumo do ensaio.");
    printf("2  -  Listar as amostras classificadas como ATENÇÃO.");
    printf("3  -  Listar as amostras classificadas como CRÍTICA.");
    printf("4  -  Gerar o arquivo relatorio.txt.");
    printf("0  -  Encerrar o programa.");
    printf("==========================================================");
    scanf("%d", &opcao);
        switch (opcao){
            case 1:
            
        }

    /* TODO: ler o nome do arquivo, carregar os dados e calcular o resumo. */
    /* TODO: implementar o menu com switch. */
    /* TODO: liberar a memoria antes de encerrar. */

    (void)ensaio;
    (void)resumo;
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
int classificarAmostra(const Amostra *a, const Ensaio *ensaio){
    float rot;
    float temp;
    float vib;

    rot =(a-> rpm - ensaio-> rpmNominal) / ensaio-> rpmNominal * 100;  //calcula o desvio de rotação.
    temp = 0.9 * (ensaio-> tempLimite); //adiquirindo valores para as comparações de 90% da temperatura limite
    vib = 0.8 *( ensaio -> vibLimite);  // 80% da vibração limite

        if(a-> temperatura >= ensaio-> tempLimite || a ->vibracao >= ensaio->vibLimite || rot >= 10 || rot <= -10){
        return 2;
        
        }else{
        if( a-> temperatura >= temp || a-> vibracao >= vib || rot >= 5 || rot <= -5){
            return 1;
        }else{
            return 0;
        }
        }
} // Comparando os dados que estão na struct amostra com os dados da struct ensaio

void calcularResumo(const Ensaio *ensaio, Resumo *resumo){
     if(ensaio-> quantidade <= 0){
            printf("Não é possível gerar resumo.");
            return;
        }//Averiguando se a quantidade for negativa ou nula

    float temp = 0,tempm = 0;
    float tempmin = ensaio->amostras[0].temperatura; //Inicializando o primeiro valor das amostras para comparar com as seguintes
    float tempmax = ensaio->amostras[0].temperatura;
    float rot = 0, rotm = 0;
    float rotmin = ensaio->amostras[0].rpm;
    float rotmax = ensaio->amostras[0].rpm;
    float vib = 0, vibm = 0;
    float vibmin = ensaio->amostras[0].vibracao;
    float vibmax = ensaio->amostras[0].vibracao;
    int norm = 0, aten = 0, critic = 0;

        for(int i = 0; i< ensaio->quantidade; i++ ){
            int classe = classificarAmostra(&ensaio->amostras[i],ensaio);
            rot += ensaio->amostras[i].rpm;

                if(rotmin >= ensaio->amostras[i].rpm){
                    rotmin = ensaio->amostras[i].rpm;
                }
                if(rotmax <= ensaio->amostras[i].rpm){
                    rotmax = ensaio->amostras[i].rpm;
                }
            temp += ensaio->amostras[i].temperatura;
                 if(tempmin >= ensaio->amostras[i].temperatura){
                    tempmin = ensaio->amostras[i].temperatura;
                }
                if(tempmax <= ensaio->amostras[i].temperatura){
                    tempmax = ensaio->amostras[i].temperatura;
                }
            vib += ensaio->amostras[i].vibracao;
            if(vibmin >= ensaio->amostras[i].vibracao){
                    vibmin = ensaio->amostras[i].vibracao;
                }
                if(vibmax <= ensaio->amostras[i].vibracao){
                    vibmax = ensaio->amostras[i].vibracao;
                }
            if(classe == 0){
                norm++;
            }else{
                if(classe == 1){
                    aten++;
                }else{
                    critic++;
                }
            }
                } //Somatório de todos os dados e aquisição de pontos extremos.
           
            rotm = rot/ensaio->quantidade;
            tempm = temp/ensaio->quantidade;
            vibm = vib/ensaio->quantidade;
            // Aquisição das médias
    resumo->medias[0]= rotm;
    resumo->medias[1]= tempm;
    resumo->medias[2]= vibm;
    resumo->extremos[0][0] = rotmax;
    resumo->extremos[0][1] = rotmin;
    resumo->extremos[1][0] = tempmax;
    resumo->extremos[1][1] = tempmin;
    resumo->extremos[2][0] = vibmax;
    resumo->extremos[2][1] = vibmin;
    resumo->contagem[0] = norm;
    resumo->contagem[1] = aten;
    resumo->contagem[2] = critic;
    // Posicionanndo os valores na struct resumo. 
}


       



