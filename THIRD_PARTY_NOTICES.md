# Créditos e avisos de terceiros

Este documento identifica projetos usados como referência. **A inclusão nesta lista não significa que seus arquivos já foram copiados para este repositório.**

## OpenArena

- Projeto original: OpenArena Team — https://www.openarena.ws/
- Engine e código de jogo: https://github.com/OpenArena/engine e https://github.com/OpenArena/gamecode
- Licença indicada pelos repositórios oficiais: GNU GPL versão 2, com opção “ou qualquer versão posterior” onde indicada.
- Créditos: OpenArena Team e contribuidores listados nos próprios arquivos de origem e avisos de copyright.

## ioquake3

OpenArena deriva do motor ioquake3/Quake III engine. Os avisos de copyright e licenças de cada componente devem ser preservados. O repositório do motor contém exceções e componentes de terceiros com termos próprios; não se deve tratar cada arquivo como se tivesse necessariamente uma licença idêntica.

## OpenArena Android — PlayFDroid

- Repositório: https://github.com/PlayFDroid/openarena-android
- Mantenedor do port Android: PlayFDroid.
- README do projeto declara engine/VM sob GPLv2 e libsdl-android sob LGPL.
- O port Android é uma referência técnica; seus scripts, alterações, bibliotecas e arquivos devem manter os avisos e licenças originais se forem incorporados futuramente.
- Nenhum arquivo do port foi importado por este commit.

## SDL / libsdl-android

O projeto Android de referência identifica o framework libsdl-android como LGPL. A licença exata e os avisos de cada cópia vendorizada devem ser conferidos nos diretórios correspondentes antes da redistribuição. Não remover avisos de copyright.

## Conteúdo do jogo (mapas, modelos, texturas, sons e outros dados)

O pacote de dados principal do OpenArena é identificado como GPL-2.0+ por distribuições Linux, por exemplo o pacote openarena-data do SUSE Package Hub. Isso permite redistribuição e modificação **dos arquivos efetivamente cobertos por essa licença**, desde que cumpridas as obrigações da GPL e preservados os avisos.

A classificação do pacote como um todo não substitui a verificação dos arquivos internos. Conteúdo adicional de terceiros, mods, mapas e pacotes baixados separadamente pode ter licenças diferentes ou restrições próprias. Consulte os arquivos README/COPYING/LICENSE dentro de cada PK3/ZIP e mantenha um inventário de autoria e licença.

## Quake III Arena

Arquivos originais de Quake III Arena (por exemplo, pak0.pk3 e outros dados proprietários) pertencem aos respectivos titulares de direitos e **não devem ser incluídos** no repositório, APK ou Releases do OpenArena Plus. Um usuário que possua esses arquivos pode importá-los localmente, se o mecanismo de jogo oferecer essa opção; isso não autoriza redistribuição.

## Regras de atribuição para contribuições futuras

1. Preservar todos os arquivos LICENSE, COPYING, COPYRIGHT, AUTHORS e README recebidos.
2. Não remover cabeçalhos de copyright nem atribuir a autoria original ao OpenArena Plus.
3. Marcar claramente arquivos modificados e documentar as alterações.
4. Para conteúdo GPL de arte/dados, publicar também os arquivos-fonte editáveis correspondentes quando exigido pela licença.
5. Registrar por arquivo/pacote: origem, autor, licença, URL, hash SHA-256 e modificações.
6. Não publicar material cuja licença ou autorização não possa ser confirmada.

Este projeto é independente e não é afiliado nem endossado oficialmente pelo OpenArena Team, id Software/Bethesda ou PlayFDroid.
