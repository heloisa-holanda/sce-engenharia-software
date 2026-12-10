# sce-engenharia-software
# 📦 SCE — Sistema de Controle de Estoque

Sistema de gerenciamento de estoque desenvolvido em linguagem C, com integração ao banco de dados SQLite e utilização do Docker para construção, distribuição e execução da aplicação em containers.

O projeto foi desenvolvido em equipe no contexto da disciplina de Engenharia de Sistemas e também foi utilizado como projeto final da disciplina de Sistemas Operacionais, do curso de Análise e Desenvolvimento de Software, no Instituto Federal de Educação, Ciência e Tecnologia do Ceará (IFCE) – Campus Horizonte.

---

## 👥 Equipe de desenvolvimento

Projeto desenvolvido por uma equipe composta por quatro integrantes:

- **Heloísa Pierre**
- **Heloísa Holanda**
- **Renata Araújo**
- **Laís de Moura**

**Professores:** Mário Wilson Paiva Pereira e José Stelio Sampaio Bastos Neto

---

## 📌 Sobre o projeto

O SCE (Sistema de Controle de Estoque) tem como objetivo auxiliar no gerenciamento de produtos, permitindo realizar operações de cadastro, consulta, atualização, remoção e acompanhamento das movimentações do estoque.

A aplicação foi desenvolvida em linguagem C e utiliza o SQLite para armazenar as informações em um banco de dados.

Além do desenvolvimento do sistema, o projeto contemplou a aplicação de diferentes modelos de processo de desenvolvimento de software e, posteriormente, a containerização com Docker, possibilitando empacotar a aplicação e seus arquivos necessários em uma imagem que pode ser executada em diferentes ambientes.

---

## 🔄 Modelos de processo de desenvolvimento de software

Durante a realização do projeto SCE, foram estudados e aplicados diferentes modelos de processo de desenvolvimento de software, permitindo à equipe conhecer abordagens distintas de organização, planejamento e implementação de sistemas.

Os modelos trabalhados foram:

### 1. Modelo Cascata

Modelo de desenvolvimento sequencial, no qual o projeto é dividido em etapas organizadas, como levantamento de requisitos, análise, projeto, implementação e testes. Cada etapa segue uma sequência previamente estabelecida.

### 2. Modelo de Prototipagem

Abordagem baseada na criação de versões iniciais do sistema, permitindo visualizar funcionalidades, avaliar ideias e identificar melhorias antes de chegar à versão desejada.

### 3. Modelo Espiral

Modelo que organiza o desenvolvimento em ciclos, considerando atividades de planejamento, análise de riscos, desenvolvimento e avaliação. Permite aprimorar o sistema gradualmente a cada ciclo.

### 4. Scrum

Framework ágil utilizado na etapa final da atividade, com organização do trabalho em sprints, definição de metas e acompanhamento das atividades realizadas pela equipe. Essa abordagem favorece a colaboração e a evolução contínua do projeto.

A experiência com esses quatro modelos proporcionou à equipe uma compreensão prática de diferentes formas de desenvolver software, desde abordagens mais sequenciais até métodos ágeis e iterativos.

---

## ⚙️ Funcionalidades do sistema

O SCE possui dois perfis de acesso, com funcionalidades específicas para cada um.

### Administrador

- Cadastrar produtos;
- Listar produtos cadastrados;
- Buscar produtos;
- Atualizar informações dos produtos;
- Remover produtos;
- Consultar relatório de produtos cadastrados;
- Consultar relatório de produtos excluídos.

### Operador

- Cadastrar produtos;
- Listar produtos cadastrados;
- Buscar produtos.

---

## 🛠️ Tecnologias e ferramentas utilizadas

| Tecnologia/Ferramenta | Aplicação no projeto                                       |
| --------------------- | ---------------------------------------------------------- |
| Linguagem C           | Desenvolvimento da aplicação                               |
| SQLite                | Gerenciamento e armazenamento dos dados                    |
| Docker                | Containerização da aplicação                               |
| Docker Hub            | Publicação e distribuição da imagem                        |
| Git                   | Versionamento do código-fonte                              |
| GitHub                | Hospedagem do repositório                                  |
| GitHub Codespaces     | Ambiente utilizado no desenvolvimento e na containerização |

---

## 📁 Estrutura do projeto

```text
sce-engenharia-software/
│
├── Dockerfile
├── README.md
├── estoque.db
├── sce_v1.c
├── sqlite3.c
└── sqlite3.h
```

### Descrição dos arquivos

- **sce_v1.c:** código-fonte principal do sistema de controle de estoque.
- **sqlite3.c:** implementação da biblioteca SQLite utilizada na compilação.
- **sqlite3.h:** arquivo de cabeçalho da biblioteca SQLite.
- **estoque.db:** banco de dados responsável pelo armazenamento das informações.
- **Dockerfile:** contém as instruções necessárias para construir a imagem Docker.
- **README.md:** documentação do projeto.

---

## 🐳 Containerização com Docker

Para facilitar a execução e a distribuição do sistema, foi criada uma imagem Docker contendo a aplicação compilada e os arquivos necessários para seu funcionamento.

O processo de construção utiliza o arquivo `Dockerfile`, que define:

1. A imagem-base Ubuntu 24.04;
2. A instalação do compilador GCC;
3. A cópia dos arquivos-fonte e da biblioteca SQLite;
4. A compilação do programa em C;
5. A organização do banco de dados no diretório `/dados`;
6. O comando de inicialização da aplicação.

### Construção da imagem

Para construir a imagem localmente, execute:

```bash
docker build -t sce:3.0 .
```

### Verificação da imagem

```bash
docker images
```

Esse comando permite visualizar as imagens disponíveis no ambiente Docker.

### Execução do sistema

A imagem final também está disponível no Docker Hub.

Para baixar a imagem:

```bash
docker pull hholanda28/controle-estoque:3.0
```

Para executar o sistema:

```bash
docker run -it hholanda28/controle-estoque:3.0
```

O parâmetro `-it` permite interagir com o sistema diretamente pelo terminal.

---

## 💾 Persistência de dados com volumes

Durante o desenvolvimento, também foi realizado um teste de persistência de dados utilizando volumes Docker.

Os volumes são recursos de armazenamento que permitem manter informações independentemente do ciclo de vida dos containers.

### Criação do volume

```bash
docker volume create sce-dados-v2
```

### Execução do container utilizando o volume

```bash
docker run -it --name sce-container-v22 \
-v sce-dados-v2:/dados sce:2.1
```

O parâmetro `-v` conecta o volume `sce-dados-v2` ao diretório `/dados` do container, onde está localizado o banco de dados.

O teste consistiu em cadastrar produtos, remover o container e criar outro utilizando o mesmo volume, verificando que as informações anteriormente armazenadas continuavam disponíveis.

**Observação:** o teste de persistência foi realizado com a imagem `sce:2.1`. A versão `3.0` corresponde à versão final publicada no Docker Hub.

---

## 🌐 Publicação e distribuição

Após a construção e os testes, a imagem final do sistema foi publicada no Docker Hub, permitindo que outros usuários possam baixá-la e executar a aplicação sem precisar realizar manualmente a compilação do código-fonte.

**Repositório no Docker Hub:**

[https://hub.docker.com/r/hholanda28/controle-estoque](https://hub.docker.com/r/hholanda28/controle-estoque)

**Repositório no GitHub:**

[https://github.com/heloisa-holanda/sce-engenharia-software](https://github.com/heloisa-holanda/sce-engenharia-software)

**Imagem publicada:**

```text
hholanda28/controle-estoque:3.0
```

---

## 🎯 Objetivos alcançados

Com a realização do projeto, a equipe pôde:

- Desenvolver um sistema de controle de estoque utilizando a linguagem C;
- Integrar uma aplicação a um banco de dados SQLite;
- Conhecer e aplicar diferentes modelos de processo de desenvolvimento de software;
- Trabalhar com versionamento e hospedagem de código utilizando Git e GitHub;
- Construir imagens e executar containers com Docker;
- Realizar testes de persistência de dados utilizando volumes;
- Publicar uma imagem no Docker Hub para distribuição da aplicação.

---

## 📚 Considerações finais

O desenvolvimento do SCE proporcionou uma experiência prática de desenvolvimento de software em equipe, envolvendo desde a implementação das funcionalidades do sistema até sua preparação para execução em containers.

Ao longo da atividade, a utilização dos modelos Cascata, Prototipagem, Espiral e Scrum permitiu compreender diferentes abordagens de desenvolvimento e organização de projetos.

Além disso, a integração com SQLite e a utilização do Docker ampliaram os conhecimentos técnicos da equipe, demonstrando a importância da organização, da persistência de dados, da portabilidade e da distribuição de aplicações.

Dessa forma, o projeto reuniu conhecimentos de programação, banco de dados, engenharia de software e containerização em uma aplicação funcional.

---

**Instituição:&#x20;**&#x49;nstituto Federal de Educação, Ciência e Tecnologia do Ceará (IFCE) – Campus Horizonte.

**Curso:** Análise e Desenvolvimento de Sistemas

**Disciplina:** Engenharia de Software e Sistemas Operacionais

**Professores:** Mário Wilson Paiva Pereira e José Stelio Sampaio Bastos Neto

**Equipe:** Heloísa Pierre, Heloísa Holanda, Renata Araújo e Laís de Moura

**Ano:** 2026
