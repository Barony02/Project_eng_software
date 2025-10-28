# Projeto C++ - NomeSignificativo

Descrição breve
---------------
Repositório exemplo para projetos em C++ seguindo o tutorial Git/GitFlow do TerraLAB.
Este projeto contém um esqueleto funcional com:
- Estrutura de diretórios pedida (src, include, bin, test, doc)
- `README.md` (este arquivo)
- `.gitignore` configurado para ignorar binários executáveis
- `Makefile` simples que compila fontes em `src/` e coloca binários em `bin/`
- Implementação e testes TDD para duas funcionalidades (fatorial e fibonacci)
- Arquivos `bib.hpp` e `bib.cpp` (onde as funções ficam)

Status
------
Os arquivos `README.md` e `src/main.cpp` estão prontos para serem adicionados e comitados (não estão empacotados como histórico Git neste ZIP). Siga as instruções abaixo para inicializar o repositório Git, criar os ramos `master`, `develop` e `staging`, e configurar os boards de issues no GitHub.

Como usar (rápido)
------------------
1. Extraia este ZIP.
2. No diretório do projeto:
```bash
git init
git checkout -b master
git add .
git commit -m "Initial commit: skeleton project"
# Crie repositório remoto no GitHub e adicione 'origin' (ex: git remote add origin git@github.com:USER/REPO.git)
git push -u origin master
git checkout -b develop
git push -u origin develop
git checkout -b staging
git push -u origin staging
```
3. Para compilar o projeto e gerar artefatos em `bin/`:
```bash
make
```
4. Para executar os testes automatizados (gera `bin/testRegressivo.exe`):
```bash
make test
./bin/testRegressivo.exe
```

Conteúdo destaque
-----------------
- `src/main.cpp`: exemplo de aplicação que usa funções de `src/bib.cpp`.
- `src/bib.hpp` / `src/bib.cpp`: duas funções implementadas com TDD (fatorial e fibonacci).
- `test/main.cpp`: testes simples que validam as funções.
- `Makefile`: regras para compilar objetos (.o), biblioteca estática (.a), biblioteca compartilhada (.so/.dll) e executáveis (.exe) no diretório `bin/`.
- `.gitignore`: ignora `bin/` e binários gerados.

Instruções de GitFlow e boards (resumo)
--------------------------------------
1. Configure os ramos `master`, `develop`, `staging` no repositório remoto conforme o tutorial do TerraLAB.
2. Crie um Project (board) com colunas: `sprint backlog`, `doing`, `waiting acceptance`, `done`.
3. Crie uma issue descrevendo a funcionalidade (ex: "feat calcularFatorial") e coloque-a em `sprint backlog`.
4. Mova a issue para `doing` quando começar a implementar e crie a branch a partir de `develop`:
```bash
git checkout develop
git checkout -b feat/calcularFatorial
# implementar, commitar, push
git push -u origin feat/calcularFatorial
```
5. Execute os testes localmente; quando aprovados, faça merge na `develop` (ou abra PR para revisão) e mova a issue para `waiting acceptance`.
6. Após aceitação, faça merge para `staging` e, posteriormente, `master` conforme o fluxo do seu time.

Licença
-------
MIT (ver LICENSE)
