/* MISSAO TECH: SALVE O SISTEMA - jogo de terminal em C11.
   Compilar: gcc -std=c11 -Wall -Wextra -Wpedantic missao_tech.c -o missao_tech
   O jogo usa apenas a biblioteca padrao de C e nao altera arquivos. */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define TOTAL_MISSOES 12
#define TOTAL_FICHAS 15
#define ALTERNATIVAS 4
#define VIDAS_INICIAIS 3

/* Uma ficha para cada problema: historia, escolhas e suas consequencias. */
typedef struct {
    char titulo[60];
    char cenario[400];
    char alternativas[ALTERNATIVAS][110];
    char feedback[ALTERNATIVAS][200];
    char dica[180];
    int correta; /* Numero da alternativa: 1, 2, 3 ou 4. */
} Missao;

/* Aceita uma unica opcao numerica. -1 significa fim da entrada. */
int lerOpcao(int minimo, int maximo) {
    char linha[80], opcao, extra;
    int caractere;
    while (1) {
        printf("Escolha > ");
        fflush(stdout);
        if (fgets(linha, sizeof(linha), stdin) == NULL) return -1;
        if (strchr(linha, '\n') == NULL && !feof(stdin)) {
            while ((caractere = getchar()) != '\n' && caractere != EOF) { }
            puts("Entrada muito longa. Digite apenas uma opcao.");
            continue;
        }
        if (sscanf(linha, " %c %c", &opcao, &extra) == 1 &&
            opcao >= '0' + minimo && opcao <= '0' + maximo)
            return opcao - '0';
        printf("Digite um numero de %d a %d.\n", minimo, maximo);
    }
}

void faixa(const char *titulo) {
    printf("\n============================================================\n");
    printf("  %s\n", titulo);
    printf("============================================================\n");
}

void regras(void) {
    faixa("MANUAL DO OPERADOR");
    puts("Recupere a central AURORA para abrir a feira de tecnologia.");
    puts("Escolha a ordem dos 3 setores: hardware, redes e programacao.");
    puts("Cada setor tem 3 missoes; a terceira pode mudar entre partidas.");
    puts("Depois, resolva os 3 passos da reativacao final.");
    puts("\nVOCE TEM 3 VIDAS. Cada escolha errada tira uma vida.");
    puts("A escolha errada fica bloqueada; voce tenta outra na mesma missao.");
    puts("Chegar a zero vidas encerra o jogo. O limite e de 3 vidas.");
    puts("Entradas invalidas e escolhas ja bloqueadas nao custam vidas.");
    puts("\nLIA oferece UMA dica por setor. A dica fica visivel nessa missao.");
    puts("O desafio final nao tem novas dicas: use o que aprendeu.");
    puts("\nPONTOS POR MISSAO: hardware 100; redes 150; codigo 200; final 300.");
    puts("Cada erro na missao reduz o premio em 25 pontos; uma dica reduz 25.");
    puts("Pontos anteriores sao preservados. As missoes somam ate 2250 pontos.");
    puts("\nRECOMPENSA POR SETOR: escolha recuperar 1 vida OU ganhar 50 pontos.");
    puts("Com as vidas cheias, voce ganha os 50 pontos automaticamente.");
    puts("A recompensa acontece uma vez por setor. Maximo total: 2400 pontos.");
    puts("\nMEDALHAS: ouro sem erros ou dicas; prata com ate 1 erro, se nao");
    puts("conseguir ouro; bronze nas demais vitorias.");
    puts("1-4: agir | 5: pedir dica | 0: abandonar com confirmacao.");
    puts("O recorde considera apenas vitorias e dura enquanto o jogo esta aberto.");
}

void painel(int concluidas, int vidas, int pontos, int modulos[]) {
    printf("\nVIDAS: ");
    for (int i = 0; i < VIDAS_INICIAIS; i++) printf(i < vidas ? "[*]" : "[ ]");
    printf("   PONTOS: %d\nPROGRESSO: [", pontos);
    for (int i = 0; i < TOTAL_MISSOES; i++) putchar(i < concluidas ? '#' : '.');
    printf("] %d/%d\n", concluidas, TOTAL_MISSOES);
    printf("MODULOS: hardware [%s] | rede [%s] | codigo [%s]\n",
           modulos[0] ? "OK" : "--", modulos[1] ? "OK" : "--",
           modulos[2] ? "OK" : "--");
}

void mostrarMissao(Missao missao, int bloqueadas[], int dicaVisivel) {
    printf("\n>>> %s\n%s\n\n", missao.titulo, missao.cenario);
    for (int i = 0; i < ALTERNATIVAS; i++)
        printf("%d - %s\n", i + 1, bloqueadas[i] ? "[Tentativa descartada]" : missao.alternativas[i]);
    if (dicaVisivel) printf("\nLIA / DICA: %s\n", missao.dica);
}

int confirmarSaida(void) {
    puts("Abandonar esta partida? 1 - Sim | 0 - Continuar");
    return lerOpcao(0, 1) != 0;
}

/* So permite entrar em setores que ainda nao foram recuperados. */
int escolherSetor(int modulos[]) {
    const char *nomes[] = {"Hardware", "Redes", "Programacao"};
    while (1) {
        int escolha;
        faixa("MAPA DA CENTRAL / ESCOLHA O PROXIMO REPARO");
        for (int i = 0; i < 3; i++)
            printf("%d - %s [%s]\n", i + 1, nomes[i], modulos[i] ? "recuperado" : "pendente");
        puts("0 - Abandonar");
        escolha = lerOpcao(0, 3);
        if (escolha == -1) return -1;
        if (escolha == 0) {
            if (confirmarSaida()) return -1;
        } else if (modulos[escolha - 1]) puts("Este setor ja foi recuperado. Escolha outro.");
        else return escolha - 1;
    }
}

/* Retorna 1 para recuperar vida, 2 para pontos ou -1 para sair. */
int escolherRecompensa(int vidas) {
    if (vidas == VIDAS_INICIAIS) {
        puts("Vidas cheias! Recompensa automatica: +50 pontos.");
        return 2;
    }
    while (1) {
        int escolha;
        faixa("RECOMPENSA / SEGURANCA OU PONTUACAO?");
        printf("Voce esta com %d de %d vidas.\n", vidas, VIDAS_INICIAIS);
        puts("1 - Recuperar uma vida\n2 - Ganhar 50 pontos\n0 - Abandonar");
        escolha = lerOpcao(0, 2);
        if (escolha == -1) return -1;
        if (escolha == 0) {
            if (confirmarSaida()) return -1;
        } else return escolha;
    }
}

/* Retorna a pontuacao de uma vitoria ou -1 se perder/interromper. */
int jogar(Missao missoes[]) {
    const char *etapas[] = {"SETOR / HARDWARE", "SETOR / REDES",
                           "SETOR / PROGRAMACAO", "FINAL / REATIVACAO"};
    const char *aberturas[] = {
        "LIA: A tela apagou e o projeto ainda nao foi salvo. Vamos por partes.",
        "LIA: Vamos restabelecer a conexao e verificar o acesso ao painel da feira.",
        "LIA: Encontrei falhas no programa de controle. Vamos revisar o codigo.",
        "LIA: Tudo reparado! Falta reativar a central com os procedimentos certos."
    };
    int vidas = VIDAS_INICIAIS, pontos = 0, concluidas = 0, erros = 0;
    int dicasDisponiveis[3] = {1, 1, 1}, dicasUsadas = 0;
    int modulos[3] = {0, 0, 0}, etapa = 0, vidasRecuperadas = 0;

    faixa("CONEXAO COM A CENTRAL AURORA");
    puts("A feira da escola vai comecar, mas a central de apresentacoes travou.");
    puts("Seu terminal de manutencao continua funcionando. LIA sera sua assistente.");
    puts("Os tres setores estao acessiveis: voce decide a ordem dos reparos.");
    puts("Diagnostique as falhas, recupere os tres modulos e coloque tudo online.");

    for (int i = 0; i < TOTAL_MISSOES; i++) {
        int indice, valorBase;
        int bloqueadas[ALTERNATIVAS] = {0}, dicaVisivel = 0, errosNaMissao = 0;
        if (i % 3 == 0) {
            etapa = i < 9 ? escolherSetor(modulos) : 3;
            if (etapa == -1) { puts("Partida interrompida."); return -1; }
            faixa(etapas[etapa]);
            puts(aberturas[etapa]);
        }
        valorBase = etapa == 3 ? 300 : 100 + etapa * 50;
        indice = etapa * 3 + i % 3;
        /* Sorteia uma das duas versoes da terceira missao de cada setor. */
        if (etapa < 3 && i % 3 == 2 && rand() % 2 == 1) indice = TOTAL_MISSOES + etapa;

        /* A missao so avanca quando o procedimento correto e escolhido. */
        while (1) {
            int escolha;
            painel(concluidas, vidas, pontos, modulos);
            mostrarMissao(missoes[indice], bloqueadas, dicaVisivel);
            if (etapa < 3)
                printf("\nDica do setor: %s\n", dicasDisponiveis[etapa] ? "disponivel" : "ja utilizada");
            else puts("\nLIA: No final, voce assume o controle. Nao ha novas dicas.");
            puts("1-4: agir | 5: dica | 0: abandonar");
            escolha = lerOpcao(0, 5);
            if (escolha == -1) { puts("Entrada encerrada. Missao interrompida."); return -1; }

            if (escolha == 0) {
                if (confirmarSaida()) { puts("Partida interrompida. A central aguarda uma nova tentativa."); return -1; }
                continue;
            }
            if (escolha == 5) {
                if (etapa == 3) puts("LIA: A reativacao final deve ser feita sem novas dicas.");
                else if (dicaVisivel) puts("A dica desta missao ja esta na tela. Nao ha novo desconto.");
                else if (!dicasDisponiveis[etapa]) puts("Voce ja usou a dica deste setor.");
                else {
                    dicasDisponiveis[etapa] = 0;
                    dicaVisivel = 1;
                    dicasUsadas++;
                }
                continue;
            }
            if (bloqueadas[escolha - 1]) {
                puts("Essa tentativa ja foi descartada. Nenhuma vida foi perdida.");
                continue;
            }

            printf("\nLIA: %s\n", missoes[indice].feedback[escolha - 1]);
            if (escolha == missoes[indice].correta) {
                int ganho = valorBase - 25 * errosNaMissao - 25 * dicaVisivel;
                pontos += ganho;
                concluidas++;
                printf("[MISSAO RESOLVIDA] +%d pontos.\n", ganho);
                break;
            }

            bloqueadas[escolha - 1] = 1;
            errosNaMissao++;
            erros++;
            vidas--;
            printf("[PROCEDIMENTO FALHOU] -1 vida. Restam %d.\n", vidas);
            if (vidas == 0) {
                faixa("MISSAO FALHOU / CENTRAL OFFLINE");
                painel(concluidas, vidas, pontos, modulos);
                printf("Erros: %d | Dicas usadas: %d\n", erros, dicasUsadas);
                puts("LIA: Agora voce conhece melhor o problema. Uma nova tentativa comeca do zero.");
                return -1;
            }
        }
        if (i % 3 == 2 && etapa < 3) {
            int recompensa;
            modulos[etapa] = 1;
            printf("\n[MODULO RECUPERADO] %s concluido!\n", etapas[etapa]);
            recompensa = escolherRecompensa(vidas);
            if (recompensa == -1) { puts("Partida interrompida."); return -1; }
            if (recompensa == 1) {
                vidas++;
                vidasRecuperadas++;
                printf("LIA: Reparo aplicado! Agora voce tem %d vidas.\n", vidas);
            } else {
                pontos += 50;
                puts("[RECOMPENSA RECEBIDA] +50 pontos.");
            }
        }
    }

    faixa("SISTEMA ONLINE / MISSAO CUMPRIDA!");
    painel(concluidas, vidas, pontos, modulos);
    puts("As telas da feira acendem. Os projetos voltam ao ar. Voce salvou a abertura!");
    printf("Erros: %d | Dicas usadas: %d\n", erros, dicasUsadas);
    printf("Vidas recuperadas durante a aventura: %d\n", vidasRecuperadas);
    if (erros == 0 && dicasUsadas == 0) puts("MEDALHA DE OURO / Especialista AURORA: operacao perfeita!");
    else if (erros <= 1) puts("MEDALHA DE PRATA / Analista AURORA: central recuperada!");
    else puts("MEDALHA DE BRONZE / Tecnico AURORA: voce resistiu ate o fim!");
    return pontos;
}

int main(void) {
    /* 3 fichas por setor, 3 para o final e 3 variacoes extras. */
    Missao missoes[TOTAL_FICHAS] = {
        {"01 / A tela apagou",
         "O gabinete esta ligado. O monitor mostra 'Sem sinal'.\n"
         "Voce encontra o cabo HDMI desconectado atras do monitor.",
         {"Reinstalar o sistema operacional", "Reconectar o cabo HDMI",
          "Apagar os arquivos do projeto", "Aumentar o volume do computador"},
         {"Reinstalar o sistema nao reconecta um cabo de video.",
          "Imagem recuperada! O HDMI transporta o sinal de video ate o monitor.",
          "Apagar arquivos nao resolve uma conexao de video interrompida.",
          "O volume controla o audio. O problema observado e a conexao de video."},
         "Siga a evidencia fisica: o monitor esta sem conexao com o computador.", 2},
        {"02 / Tudo esta lento",
         "A imagem voltou, mas ha muitos programas abertos.\n"
         "O diagnostico mostra: RAM 96%, processador 25%, SSD com espaco livre.",
         {"Mudar o papel de parede", "Desligar o monitor", "Apagar a pasta do projeto",
          "Fechar programas que nao estao sendo usados"},
         {"Mudar a imagem de fundo nao resolve o uso alto de memoria pelos programas.",
          "Desligar o monitor nao encerra os programas que consomem RAM.",
          "O SSD tem espaco. Apagar o projeto nao resolve o consumo de RAM.",
          "Boa! Encerrar programas desnecessarios libera memoria RAM para o projeto."},
         "Os dados temporarios dos programas em uso ocupam a memoria RAM.", 4},
        {"03 / Nao perca o projeto",
         "O projeto da feira esta aberto no editor, mas ainda nao foi salvo.\n"
         "Qual componente pode guardar o arquivo mesmo depois de desligar?",
         {"Memoria RAM", "Processador", "SSD", "Memoria cache do processador"},
         {"A RAM e volatil: normalmente perde seu conteudo ao desligar.",
          "O processador executa instrucoes; nao e o local para salvar esse arquivo.",
          "Projeto salvo no SSD. O armazenamento preserva arquivos sem energia.",
          "A cache acelera o acesso a dados, mas nao substitui o armazenamento de arquivos."},
         "Procure um dispositivo de armazenamento, nao uma memoria temporaria.", 3},

        {"04 / Sem conexao",
         "O Wi-Fi da escola funciona em outros aparelhos. Neste computador,\n"
         "o Wi-Fi esta desligado e o modo aviao esta ativado. O que fazer?",
         {"Desativar o modo aviao e ligar o Wi-Fi", "Trocar o cabo HDMI",
          "Diminuir o brilho da tela", "Reinstalar o editor de texto"},
         {"Conexao recuperada! O radio Wi-Fi precisava estar habilitado.",
          "O HDMI transporta video; ele nao habilita a rede sem fio.",
          "O brilho da tela nao muda a configuracao do Wi-Fi.",
          "O editor nao controla o modo aviao nem o adaptador de rede."},
         "O proprio diagnostico mostra qual configuracao impede a conexao.", 1},
        {"05 / O nome nao funciona",
         "O teste de rede alcanca o servidor pelo endereco IP.\n"
         "A consulta do nome oficial falha: 'Nao foi possivel resolver o nome'.",
         {"Trocar o teclado", "Formatar o SSD", "Revisar a configuracao de DNS",
          "Aumentar a resolucao da tela"},
         {"O teclado nao faz a traducao de nomes de dominio.",
          "O teste ja mostrou conectividade por IP. Formatar o SSD nao e o diagnostico indicado.",
          "Nome resolvido! O DNS permite consultar enderecos IP a partir de nomes.",
          "A resolucao da tela nao interfere na resolucao de nomes da rede."},
         "Qual servico relaciona o nome de um site ao seu endereco na rede?", 3},
        {"06 / A mensagem suspeita",
         "Chega uma mensagem urgente pedindo a senha da escola em um link\n"
         "desconhecido. Voce ja conhece o endereco oficial do painel. Como agir?",
         {"Enviar a senha na resposta", "Abrir o link e digitar a senha",
          "Encaminhar a senha para os colegas", "Acessar o endereco oficial conhecido e verificar o aviso"},
         {"A mensagem nao comprova quem pediu a senha. Nao entregue a credencial por ela.",
          "Um link desconhecido pode levar a uma pagina falsa que captura senhas.",
          "Compartilhar a senha amplia a exposicao e nao confirma a origem do aviso.",
          "Acesso verificado pelo canal oficial. Mensagens falsas podem tentar capturar credenciais."},
         "A urgencia nao prova a autenticidade. Use o endereco que voce ja conhece.", 4},

        {"07 / Comparar ou atribuir?",
         "O programa deveria verificar se vidas vale zero. Ha um erro:\n"
         "    if (vidas = 0) { printf(\"Parar\"); }\nQual condicao faz a comparacao correta?",
         {"vidas = 0", "vidas == 0", "vidas + 0", "vidas * 0"},
         {"Um unico sinal de igual atribui o valor zero a vidas.",
          "Correto! Em C, == compara valores; = faz uma atribuicao.",
          "Somar zero produz um valor, mas nao testa se vidas e igual a zero.",
          "Multiplicar por zero sempre resulta em zero; nao faz a comparacao desejada."},
         "Para comparar igualdade em C, o sinal de igual aparece duas vezes.", 2},
        {"08 / Uma posicao a mais",
         "O vetor tem tres elementos, mas o laco acessa uma posicao extra:\n"
         "    int portas[3] = {1, 1, 1};\n    for (int i = 0; i <= 3; i++)\nQual condicao deve substituir i <= 3?",
         {"i < 3", "i <= 3", "i <= 4", "i == 3"},
         {"Limites corrigidos! Os indices validos desse vetor sao 0, 1 e 2.",
          "Essa condicao ainda permite i igual a 3, fora do vetor.",
          "Essa condicao permite ainda mais acessos fora dos limites.",
          "O laco comeca com i igual a zero. Com i == 3, ele nem executaria."},
         "A contagem comeca em zero. Um vetor de tamanho 3 termina no indice 2.", 1},
        {"09 / Onde guardar a entrada?",
         "O programa precisa ler um inteiro, mas a chamada esta errada:\n"
         "    int opcao;\n    scanf(\"%d\", opcao);\nQual deve ser o segundo argumento?",
         {"opcao + 1", "0", "opcao", "&opcao"},
         {"Somar 1 nao fornece o endereco da variavel para scanf.",
          "Zero nao fornece um endereco valido para armazenar esse inteiro.",
          "Para %d, scanf precisa do endereco da variavel, nao do valor dela.",
          "Entrada corrigida! &opcao fornece o endereco em que scanf deve gravar o inteiro."},
         "O operador & permite obter o endereco de uma variavel.", 4},

        {"10 / Preparar a reinicializacao",
         "Voce fez novas alteracoes no projeto. Elas estao apenas no editor.\n"
         "A central precisa reiniciar. Qual procedimento protege esse trabalho?",
         {"Reiniciar sem salvar", "Confiar que a RAM mantera tudo",
          "Salvar no SSD e verificar uma copia de seguranca", "Apagar a versao anterior antes de salvar"},
         {"Reiniciar antes de salvar pode perder as alteracoes mantidas apenas na memoria.",
          "A memoria RAM nao preserva o trabalho quando a energia e interrompida.",
          "Trabalho protegido. O arquivo foi salvo e uma copia verificada permite recuperacao.",
          "Apagar a versao anterior primeiro pode eliminar a unica copia ja salva."},
         "", 3},
        {"11 / Reconectar pelo caminho certo",
         "Depois de reiniciar, o servidor responde por IP, mas a consulta\n"
         "ao nome oficial volta a falhar. Qual procedimento combina diagnostico e acesso seguro?",
         {"Verificar DNS e testar o endereco oficial conhecido", "Usar um link desconhecido recebido por mensagem",
          "Enviar a senha para quem prometeu ajudar", "Apagar os arquivos da apresentacao"},
         {"Acesso restaurado pelo endereco oficial. O diagnostico apontava novamente para DNS.",
          "Um link desconhecido nao corrige o DNS e pode levar a uma pagina falsa.",
          "Enviar a senha nao resolve o nome do servidor e expoe a credencial.",
          "Apagar a apresentacao nao altera a configuracao de nomes da rede."},
         "", 1},
        {"12 / Dar vida a central",
         "Cada porta ativa vale 1. Complete o teste para liberar as telas:\n"
         "    int portas[3] = {1, 1, 1};\n    int online = 0;\n"
         "    for (int i = 0; i < 3; i++) online += portas[i];\n"
         "    if (online == ___) printf(\"SISTEMA ONLINE\");",
         {"2", "3", "4", "0"},
         {"O laco soma os tres elementos, nao apenas dois.",
          "Teste aprovado! O laco soma 1 + 1 + 1. A comparacao online == 3 libera as telas.",
          "O laco executa tres vezes: i vale 0, 1 e 2. Nao ha um quarto elemento.",
          "online comeca em zero, mas recebe a soma das tres portas ativas."},
         "", 2},

        /* Uma variacao para a terceira missao de cada setor. */
        {"HARDWARE / Depois da queda de energia",
         "A central desligou durante uma queda de energia. O arquivo do\n"
         "projeto ja tinha sido salvo corretamente. Onde procurar essa copia?",
         {"No SSD usado para salvar", "Na memoria RAM", "Na memoria cache", "No processador"},
         {"Copia localizada! O SSD preserva arquivos gravados mesmo sem energia.",
          "A memoria RAM e volatil e nao mantem os dados quando perde energia.",
          "A cache e temporaria; ela nao e o local de armazenamento desse arquivo.",
          "O processador executa instrucoes, mas nao guarda esse arquivo salvo."},
         "Qual componente armazena arquivos de forma persistente?", 1},
        {"REDES / O QR code no cartaz",
         "Um adesivo cobre o QR code oficial da feira. O novo destino pede\n"
         "a senha da escola. Voce conhece o endereco oficial. Qual e a melhor acao?",
         {"Digitar a senha para testar", "Acessar o endereco oficial conhecido e avisar a organizacao",
          "Enviar a senha pelo formulario", "Compartilhar o novo link sem verificar"},
         {"Testar com a senha real pode entregar a credencial a uma pagina falsa.",
          "Boa escolha! O canal conhecido permite verificar o acesso e relatar o adesivo suspeito.",
          "Um formulario desconhecido nao comprova quem recebera sua senha.",
          "Compartilhar sem verificar pode levar outras pessoas ao mesmo problema."},
         "Um QR code tambem pode apontar para um site falso. Use o canal conhecido.", 2},
        {"CODIGO / O placar nao aparece",
         "O placar e um inteiro, mas o formato da impressao esta errado:\n"
         "    int pontos = 10;\n    printf(\"%s\", pontos);\nQual formato deve substituir %s?",
         {"%f", "%s", "%d", "%c"},
         {"%f e usado para valores de ponto flutuante, nao para esse int.",
          "%s espera uma string, nao o inteiro guardado em pontos.",
          "Placar corrigido! %d imprime um int como numero decimal.",
          "%c imprime um caractere; nao mostra o placar como numero decimal."},
         "Para imprimir um int em decimal, use o formato com a letra d.", 3}
    };
    int opcao, recorde = 0;
    srand((unsigned int)time(NULL));

    do {
        faixa("MISSAO TECH / SALVE O SISTEMA");
        puts("Escolha sua rota. Recupere os setores. Reative a central.");
        if (recorde > 0) printf("Melhor vitoria nesta sessao: %d pontos\n", recorde);
        puts("\n1 - Iniciar missao\n2 - Como jogar\n0 - Sair");
        opcao = lerOpcao(0, 2);
        if (opcao == 1) {
            int resultado = jogar(missoes);
            if (resultado > recorde) {
                recorde = resultado;
                puts("[NOVO RECORDE DA SESSAO]");
            }
        } else if (opcao == 2) regras();
    } while (opcao != 0 && opcao != -1);

    puts("\nLIA: Ate a proxima missao, operador!");
    return 0;
}
