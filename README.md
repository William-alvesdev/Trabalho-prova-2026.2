# Compressão de Imagens com AMBTC em C

Trabalho Final da disciplina **Laboratório de Programação (`04.505.23`)** — implementação completa de um codificador, decodificador, avaliador e processador em lote utilizando o algoritmo **AMBTC (*Absolute Moment Block Truncation Coding*)** para imagens em escala de cinza no formato PGM.

---

## Identificação

- **Instituição:** Instituto Federal de Educação, Ciência e Tecnologia do Ceará (IFCE) — Campus Maracanaú
- **Disciplina:** Laboratório de Programação (`04.505.23`)
- **Período:** 2026.2
- **Professor:** Daniel Ferreira
- **Aluno:** Felipe Dias da Cunha Soares
- **Tema:** Compressão e Reconstrução de Imagens Digitais com AMBTC

---

## Estrutura do Projeto

```text
.
├── src/
│   ├── bitstream.c          # Leitura e escrita bit a bit em arquivos binários
│   ├── bitstream.h
│   ├── btc.c                # Implementação do algoritmo AMBTC (codificação e decodificação)
│   ├── btc.h
│   ├── pgm.c                # Leitura, validação e escrita de imagens PGM (P2/P5)
│   └── pgm.h
├── dataset/                 # Imagens originais do conjunto USC-SIPI (.tiff)
├── pgm_images/              # Imagens convertidas para PGM P5 (39 imagens)
├── output/
│   ├── compressed/          # Arquivos binários comprimidos (.bin)
│   └── reconstructed/       # Imagens reconstruídas (*-r.pgm)
├── main.c                   # Processamento em lote e geração do CSV de métricas
├── encoder.c                # Codificador individual (.pgm -> .bin)
├── decoder.c                # Decodificador individual (.bin -> .pgm)
├── avaliador.c              # Avaliação individual para blocos 2, 4, 8 e 16
├── Makefile                 # Automação de compilação e execução (Windows/Linux)
├── .gitignore
├── resultados.csv           # Relatório gerado pelo processamento em lote
└── README.md
```

---

## Como Compilar e Executar

### Compilação via Makefile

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

Para remover executáveis e arquivos objeto:

```powershell
mingw32-make clean   # ou `make clean` no Linux/macOS
```

### Compilação Manual com `gcc`

```bash
gcc -Wall -Wextra -O2 -o main main.c src/pgm.c src/bitstream.c src/btc.c -lm
gcc -Wall -Wextra -O2 -o encoder encoder.c src/pgm.c src/bitstream.c src/btc.c -lm
gcc -Wall -Wextra -O2 -o decoder decoder.c src/pgm.c src/bitstream.c src/btc.c -lm
gcc -Wall -Wextra -O2 -o avaliador avaliador.c src/pgm.c src/bitstream.c src/btc.c -lm
```

### Execução em Lote (`main`)

```bash
./main [pasta_pgm] [tam_bloco]
```

- `pasta_pgm` (opcional): diretório com arquivos `.pgm` (padrão: `pgm_images`).
- `tam_bloco` (opcional): tamanho do bloco quadrado, potência de 2 maior ou igual a 2 (padrão: `4`).

Exemplos:

```powershell
.\main.exe
.\main.exe pgm_images 4
.\main.exe 8
```

O programa codifica cada imagem para `output/compressed/<nome>.bin`, decodifica para `output/reconstructed/<nome>-r.pgm`, calcula **BPP**, **MSE** e **PSNR** e grava todas as linhas em `resultados.csv`.

### Execução Individual

- **Codificador (`encoder`)**:

  ```bash
  ./encoder <entrada.pgm> <saida.bin> <tam_bloco>
  ```

- **Decodificador (`decoder`)**:

  ```bash
  ./decoder <entrada.bin> <saida.pgm>
  ```

- **Avaliador (`avaliador`)** (testa blocos 2, 4, 8 e 16 em uma única imagem):

  ```bash
  ./avaliador <imagem_original.pgm> <relatorio.csv>
  ```

---

## Resumo dos Resultados Obtidos (`resultados.csv`)

Execução real do processador em lote sobre as **39 imagens** em `pgm_images/` com tamanho de bloco padrão **4×4**:

| Métrica | Valor |
| :--- | :--- |
| **Imagens processadas** | 39 |
| **Tamanho do bloco** | 4×4 |
| **MSE médio** | 44.6460 |
| **PSNR médio** | 34.99 dB |
| **BPP médio** | 2.0001 bpp |
| **BPP máximo** | 2.0002 bpp |
| **Tempo total de execução** | 7.207 s |

---

## Declaração de Uso de IA

Ferramentas de inteligência artificial foram utilizadas como apoio técnico durante o desenvolvimento e a organização deste trabalho, mantendo revisão e validação integral pelo autor:

### Gemini
- **Papel:** Apoio na implementação em C, depuração e planejamento estrutural do algoritmo AMBTC, leitura/escrita de arquivos PGM e manipulação de bitstream.
- **Arquivos impactados:** `src/pgm.c`, `src/pgm.h`, `src/bitstream.c`, `src/bitstream.h`, `src/btc.c`, `src/btc.h`, `encoder.c`, `decoder.c`, `avaliador.c`.
- **Exemplos de prompts utilizados:**
  - *"Implemente funções em C para leitura e escrita bit a bit em arquivo binário usando buffer de 8 bits."*
  - *"Como estruturar o algoritmo AMBTC em C para blocos quadrados potências de 2 e calcular MSE e PSNR em imagens PGM?"*

### Antigravity
- **Papel:** Organização da estrutura de diretórios, criação do processador em lote (`main.c`) compatível com Windows/MinGW, criação do `Makefile`, `.gitignore` e redação do `README.md`.
- **Arquivos impactados:** `main.c`, `Makefile`, `.gitignore`, `README.md`, além dos ajustes de caminhos de `#include` em `encoder.c`, `decoder.c` e `avaliador.c`.
- **Exemplos de prompts utilizados:**
  - *"Organize os arquivos em src/, atualize os #includes na raiz e crie um main.c em C para processar em lote todas as imagens .pgm com dirent.h no Windows, gerando resultados.csv."*
  - *"Crie um Makefile compatível com MinGW no Windows, um .gitignore e um README.md com o resumo real de resultados."*
