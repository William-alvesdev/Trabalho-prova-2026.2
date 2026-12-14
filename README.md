# Compressão de Imagens por Truncamento de Blocos (AMBTC)

Trabalho Final da disciplina **Laboratório de Programação (`04.505.23`)** — implementação em linguagem C de um sistema completo de compressão e reconstrução de imagens digitais no formato PGM utilizando o algoritmo **AMBTC (*Absolute Moment Block Truncation Coding*)**.

---

## Identificação

- **Instituição:** Instituto Federal de Educação, Ciência e Tecnologia do Ceará (IFCE) — Campus Maracanaú
- **Disciplina:** Laboratório de Programação (`04.505.23`)
- **Período:** 2026.2
- **Professor:** Daniel Ferreira
- **Equipe:**
  - Felipe Dias da Cunha Soares — Matrícula `20261045050531`

---

## Estrutura do Projeto

```text
.
├── src/
│   ├── bitstream.c          # Leitura e escrita bit a bit em arquivos binários
│   ├── bitstream.h
│   ├── btc.c                # Codificação e decodificação AMBTC
│   ├── btc.h
│   ├── pgm.c                # Leitura, validação de dimensões e escrita PGM (P2/P5)
│   └── pgm.h
├── dataset/                 # Imagens originais do conjunto USC-SIPI (.tiff)
├── pgm_images/              # Imagens em formato PGM P5 para processamento (39 imagens)
├── output/
│   ├── compressed/          # Bitstreams comprimidos (.bin)
│   └── reconstructed/       # Imagens reconstruídas (*-r.pgm)
├── main.c                   # Processamento em lote e geração consolidada de resultados.csv
├── encoder.c                # Programa de linha de comando para codificação individual
├── decoder.c                # Programa de linha de comando para decodificação individual
├── avaliador.c              # Programa de linha de comando para cálculo de MSE, PSNR e BPP
├── Makefile                 # Compilação separada (.o) + linkedição e automação
├── .gitignore
├── resultados.csv           # Relatório oficial por imagem gerado pelo processamento
└── README.md
```

---

## Como Compilar e Executar

### Compilação via Makefile (compilação separada e linkedição)

O `Makefile` compila cada módulo em arquivos objeto (`.o`) com `-Wall -Wextra -O2` e realiza a linkedição final com `-lm` (apenas biblioteca padrão da linguagem C).

No **Windows (MinGW-w64)**:

```powershell
mingw32-make all
mingw32-make run
```

No **Linux / macOS**:

```bash
make all
make run
```

Para remover executáveis e arquivos objeto (`.o`):

```powershell
mingw32-make clean   # ou `make clean` no Linux/macOS
```

### Compilação Manual com `gcc`

```bash
gcc -Wall -Wextra -O2 -c src/pgm.c -o src/pgm.o
gcc -Wall -Wextra -O2 -c src/bitstream.c -o src/bitstream.o
gcc -Wall -Wextra -O2 -c src/btc.c -o src/btc.o
gcc -Wall -Wextra -O2 -c main.c -o main.o
gcc -Wall -Wextra -O2 -c encoder.c -o encoder.o
gcc -Wall -Wextra -O2 -c decoder.c -o decoder.o
gcc -Wall -Wextra -O2 -c avaliador.c -o avaliador.o

gcc -o main main.o src/pgm.o src/bitstream.o src/btc.o -lm
gcc -o encoder encoder.o src/pgm.o src/bitstream.o src/btc.o -lm
gcc -o decoder decoder.o src/pgm.o src/bitstream.o src/btc.o -lm
gcc -o avaliador avaliador.o src/pgm.o src/bitstream.o src/btc.o -lm
```

### Execução Individual (padrão do enunciado)

As imagens de entrada devem ser PGM quadradas com lado `128`, `256`, `512` ou `1024`, e o tamanho do bloco deve ser potência de 2 (`2`, `4`, `8`, `16`, ...).

- **Codificador (`encoder`)** (`tam_bloco` opcional, padrão `4`):

  ```bash
  ./encoder <entrada.pgm> <saida.bin> [tam_bloco]
  ```

- **Decodificador (`decoder`)** (lê todos os parâmetros diretamente do cabeçalho do `.bin`):

  ```bash
  ./decoder <entrada.bin> <reconstruida.pgm>
  ```

- **Avaliador (`avaliador`)** (exibe MSE, PSNR e BPP e acrescenta uma linha ao `resultados.csv`; `parametros` é opcional):

  ```bash
  ./avaliador <entrada.pgm> <reconstruida.pgm> <saida.bin> [parametros]
  ```

Exemplo completo no Windows:

```powershell
.\encoder.exe pgm_images/house.pgm output/compressed/house.bin 4
.\decoder.exe output/compressed/house.bin output/reconstructed/house-r.pgm
.\avaliador.exe pgm_images/house.pgm output/reconstructed/house-r.pgm output/compressed/house.bin
```

### Execução em Lote (`main`)

```bash
./main [pasta_pgm] [tam_bloco]
```

- `pasta_pgm` (opcional): diretório com imagens `.pgm` (padrão: `pgm_images`).
- `tam_bloco` (opcional): lado do bloco quadrado, potência de 2 maior ou igual a 2 (padrão: `4`).

Para cada `.pgm`, o `main` gera `output/compressed/<nome>.bin`, `output/reconstructed/<nome>-r.pgm` e grava os resultados em `resultados.csv` com as colunas `imagem,largura,altura,bytes,bpp,mse,psnr,parametros`.

---

## Evolução dos Resultados (39 imagens)

| Versão | Parâmetros | BPP máximo | PSNR médio (dB) | MSE médio | Tempo total |
| :--- | :--- | :--- | :--- | :--- | :--- |
| AMBTC básico 4×4 (referência) | `bloco=4;bits=8` | 2.0002 | 34.99 | 44.6460 | 1.159 s |

Resumo da execução atual sobre as 39 imagens de `pgm_images/`:

- **Imagens processadas:** 39
- **BPP médio:** 2.0001 bpp
- **BPP máximo:** 2.0002 bpp
- **PSNR médio:** 34.99 dB
- **MSE médio:** 44.6460

---

## Declaração de uso de IA

Ferramentas de Inteligência Artificial generativa foram utilizadas como apoio técnico durante o desenvolvimento e a organização deste trabalho, mantendo revisão e validação integral pelo autor:

### Ferramentas e finalidade

- **Google Gemini:** apoio na implementação inicial em C do algoritmo AMBTC, leitura/escrita PGM (`P2`/`P5`), manipulação de *bitstream*, depuração e planejamento estrutural.
- **Antigravity (Gemini):** organização de diretórios (`src/`, `output/`), implementação do processamento em lote (`main.c`), adequação dos executáveis e CSV ao enunciado (`encoder.c`, `avaliador.c`), criação do `Makefile` com compilação separada, `.gitignore` e redação deste `README.md`.

### Arquivos e funções com contribuição de IA

- `src/pgm.c` e `src/pgm.h` (`validar_dimensao`, `ler_pgm`, `salvar_pgm`)
- `src/bitstream.c` e `src/bitstream.h` (`escrever_bit`, `escrever_bits`, `ler_bit`, `ler_bits`)
- `src/btc.c` e `src/btc.h` (`codificar_ambtc`, `decodificar_ambtc`)
- `encoder.c`, `decoder.c`, `avaliador.c` (`calcular_mse`, `calcular_psnr`, geração/append do CSV) e `main.c`
- `Makefile`, `.gitignore` e `README.md`

### Verificação e adaptação pela equipe

Todo o código foi revisado, compilado localmente no Windows com `gcc` (MinGW-w64 `16.2.0`) usando `-Wall -Wextra -O2` (zero avisos e zero erros) com compilação separada em `.o` e linkedição, e validado por testes individuais (`encoder`, `decoder`, `avaliador`) e execução em lote nas 39 imagens, conferindo todas as 40 linhas e os valores calculados em `resultados.csv`.

### Exemplos de prompts utilizados

- *"Implemente funções em C para leitura e escrita bit a bit em arquivo binário usando buffer de 8 bits."*
- *"Como estruturar o algoritmo AMBTC em C para blocos quadrados potências de 2 e calcular MSE e PSNR em imagens PGM?"*
- *"Organize os arquivos em src/, crie o processamento em lote em main.c para Windows com dirent.h e ajuste o avaliador e o Makefile às regras do enunciado."*
