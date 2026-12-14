# OpenArena Plus

Projeto comunitário para modernizar o OpenArena e desenvolver uma experiência Android própria.

## Organização do repositório

O projeto mantém o aplicativo e os dados do jogo em áreas separadas:

| Pasta | Conteúdo |
|---|---|
| [`app/`](app/) | Código-fonte Android, menus, interface, integração com a engine e configuração de compilação. |
| [`game-data/baseoa/`](game-data/baseoa/) | Pacotes de dados do jogo (`.pk3`), separados do código do aplicativo. |

A estrutura foi preparada para que possamos trabalhar na evolução dos menus e na integração entre o aplicativo Android e a engine sem misturar os arquivos de dados.

**Estado atual:** as pastas estão preparadas, mas a árvore atual do GitHub ainda não contém o código-fonte Android nem os arquivos PK3. Eles serão adicionados nas respectivas pastas quando estiverem disponíveis no repositório.

## Referências

- OpenArena: https://www.openarena.ws/
- OpenArena Android (PlayFDroid): https://github.com/PlayFDroid/openarena-android
- Engine ioquake3/OpenArena: https://github.com/OpenArena/engine
- Game code OpenArena: https://github.com/OpenArena/gamecode

## Licenças

O código do engine/gamecode OpenArena é distribuído sob GPL-2.0 ou posterior conforme os respectivos projetos. Bibliotecas e componentes Android podem ter licenças próprias. Os dados do jogo devem ser auditados por pacote/arquivo antes de serem republicados; não presuma que qualquer arquivo encontrado em um mirror tenha a mesma licença.

Consulte [créditos e licenças](THIRD_PARTY_NOTICES.md) e a [política dos dados](ASSET_POLICY.md).

Este projeto não é afiliado nem endossado oficialmente pelo time OpenArena ou pelo PlayFDroid.
