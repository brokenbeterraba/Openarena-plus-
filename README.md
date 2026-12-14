# OpenArena Plus

Projeto comunitário para modernizar o OpenArena e desenvolver uma experiência Android própria.

## Estrutura do repositório

O aplicativo e os dados distribuídos do jogo ficam separados:

| Caminho | Conteúdo |
|---|---|
| [`app/`](app/) | Código Android, integração SDL/engine, menus, interface, recursos Android e scripts de compilação. |
| [`game-data/baseoa/`](game-data/baseoa/) | 11 pacotes PK3 do conjunto de dados OpenArena 0.8.8. |
| [`game-data/MANIFEST.sha256`](game-data/MANIFEST.sha256) | Hashes SHA-256 dos pacotes para verificação de integridade. |
| [`game-data/SOURCES.md`](game-data/SOURCES.md) | Origem e identificação do conjunto de dados. |

## Importação concluída

- O código Android foi importado para `app/` a partir de [PlayFDroid/openarena-android](https://github.com/PlayFDroid/openarena-android).
- Os 11 arquivos PK3 do pacote `data-0.8.8.zip` (release 0.8.8.39) foram colocados individualmente em `game-data/baseoa/`.
- A árvore atual contém 5.268 entradas em `app/` e 11 pacotes PK3 em `game-data/baseoa/`.
- Os recursos `AndroidData` usados pelo script de empacotamento upstream permanecem dentro de `app/`; movê-los exige atualizar e testar o processo de build. Os dados oficiais externos ficam separados em `game-data/`.

## Próxima etapa

Trabalhar nos menus Android e na integração entre o aplicativo e a engine, preservando a separação dos pacotes de dados. Antes de redistribuir cada PK3, conferir sua licença individual; pacotes comunitários podem ter condições próprias.

## Referências

- OpenArena: https://www.openarena.ws/
- Código Android de referência: https://github.com/PlayFDroid/openarena-android
- Engine OpenArena: https://github.com/OpenArena/engine
- Game code OpenArena: https://github.com/OpenArena/gamecode
- Dados 0.8.8.39: https://github.com/pelya/openarena-engine/releases/tag/0.8.8.39

## Licenças

O código do port inclui componentes com licenças diferentes, incluindo GPL e LGPL. Preserve os avisos e arquivos de licença incluídos em `app/`. Os dados do jogo devem ser auditados por pacote/arquivo antes de serem republicados; não presuma que todos os arquivos de um arquivo ZIP tenham a mesma licença.

Consulte [créditos e licenças](THIRD_PARTY_NOTICES.md) e a [política dos dados](ASSET_POLICY.md).

Este projeto não é afiliado nem endossado oficialmente pelo time OpenArena ou pelo PlayFDroid.
