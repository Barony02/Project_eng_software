Documentação rápida
===================

- Estrutura de diretórios:
  - src/: código-fonte (.cpp)
  - include/: headers públicos (se houver)
  - bin/: saída de build (executáveis, objetos, libs)
  - test/: testes automatizados (TDD)
  - doc/: documentação adicional

- Como rodar os testes:
  1. make test
  2. ./bin/testRegressivo.exe

- Observações:
  - O Makefile é propositalmente simples e didático. Em projetos reais você pode querer usar CMake e um layout mais avançado.
