# Simulador Visual de Deque Circular

Projeto desenvolvido em linguagem C para a disciplina de Estruturas de Dados, com utilização da biblioteca SDL3 para representação gráfica e animação das operações.

## Sobre o projeto

O simulador implementa um Deque Circular utilizando uma lista duplamente encadeada, permitindo inserir e remover elementos tanto no início quanto no final da estrutura.

A interface gráfica permite visualizar os elementos, suas conexões e as alterações realizadas durante as operações.

## Funcionalidades

- Inserção de elementos no início.
- Inserção de elementos no final.
- Remoção de elementos no início.
- Remoção de elementos no final.
- Representação dos ponteiros `prox` e `ant`.
- Visualização das conexões circulares.
- Animações de inserção e remoção.
- Controle de capacidade máxima de 8 elementos.
- Identificação de deque cheio e deque vazio.

## Tecnologias utilizadas

- Linguagem C
- SDL3
- Visual Studio Code
- MinGW

## Controles

| Tecla | Operação |
|---|---|
| A | Inserir no início |
| D | Inserir no final |
| Enter | Inserir no final |
| Q | Remover do início |
| E | Remover do final |
| Backspace | Apagar valor digitado |
| Esc | Sair |

## Organização do projeto

```text
simulador-deque-circular/
├── src/
│   ├── main.c
│   ├── deque.c
│   ├── deque.h
│   └── interface.c
├── .vscode/
│   ├── tasks.json
│   └── c_cpp_properties.json
└── README.md
```

## Execução

Para executar o projeto, é necessário possuir:

- Compilador GCC compatível com MinGW.
- Biblioteca SDL3 compatível com a arquitetura do compilador.
- Visual Studio Code ou outro ambiente de desenvolvimento C.

Os caminhos de inclusão e bibliotecas devem ser configurados de acordo com a instalação local da SDL3.

## Integrantes

- Melany Larissa Jaras Fernandes Salinas
- Marinete da Silva Oliveira

## Objetivo acadêmico

Demonstrar na prática o funcionamento de uma estrutura de dados do tipo deque circular, utilizando ponteiros, alocação dinâmica de memória e representação gráfica das operações.
