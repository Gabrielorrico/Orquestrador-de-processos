# ProcessFlow - Orquestrador de Processos

![C Language](https://img.shields.io/badge/Language-C-blue.svg)
![Platform](https://img.shields.io/badge/Platform-Linux%20%7C%20WSL-orange.svg)

**ProcessFlow** é um orquestrador de processos no estilo *shell*, desenvolvido em C, que permite cadastrar e executar tarefas (programas do sistema) por meio de processos filhos usando chamadas de sistema POSIX como `fork()`, `exec()`, `wait()` / `waitpid()`, `pipe()` e `dup2()`.

---

##  Modos de Operação

O programa suporta dois modos de operação:

1. **Modo Interativo:** Apresenta o prompt `processflow>` para o usuário digitar e executar comandos em tempo real.
2. **Modo Workflow:** Recebe um arquivo `.pf` como argumento contendo uma lista de comandos a serem executados em sequência, sem exibir o prompt.

---

##  Funcionalidades 

| Funcionalidade | Descrição |  |
| :--- | :--- | :---: |
| Execução simples | Execução de comandos individuais (`task` / `run`) e comando `exit` | |
| Execução sequencial | Execução encadeada de tarefas (`run sequential`) | 
| Execução paralela | Inicialização simultânea de tarefas (`run parallel`) | 
| Pipes | Comunicação via pipeline entre tarefas (`run pipe`) | 
| Redirecionamento de Entrada | Redirecionamento de `stdin` (`input`) | 
| Redirecionamento de Saída | Redirecionamento de `stdout` (`output`) | 
| Append | Redirecionamento de saída em modo anexar (`append`) | 
| Diretório de trabalho | Alteração de diretório ativo (`workdir`) | 
| Execução em Background | Início de tarefas em segundo plano (`start`) | 
| Listagem de Jobs | Exibição de processos em background (`jobs`) | 
| Espera de Job | Sincronização de job específico (`wait`) | 
| Modo Workflow | Leitura e processamento de arquivos `.pf` | 
| Tratamento de Erros | Trata argumentos inválidos e programas inexistentes | 

---

##  Ambiente de Desenvolvimento

Este projeto foi desenvolvido e testado em ambiente **WSL (Windows Subsystem for Linux)** rodando a distribuição **Ubuntu** sobre o Windows.

### Requisitos
* Compilador C (`gcc` ou `clang`)
* Utilitário `make`
* Ambiente Unix / Linux / WSL

---

##  Como Compilar 

### 1. Clonar o Repositório e entrar na pasta
```bash
git clone https://github.com/Gabrielorrico/Orquestrador-de-processos.git

cd agbo
```
### 2. make 
```bash
make
```
##  Como executar
modo iterativo:
```bash
./processflow
```
modo workflow:
```bash
./processflow arquivo.pf
```