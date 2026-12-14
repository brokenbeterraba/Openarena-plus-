# Política de uso dos dados do OpenArena

## O que pode ser reutilizado

O conteúdo oficial principal do OpenArena 0.8.8 é identificado por distribuições Linux como GPL-2.0+. Para os arquivos que estejam realmente sob GPL-2.0+, em geral é permitido:

- executar o jogo para qualquer finalidade;
- copiar e redistribuir o conteúdo;
- modificar mapas, modelos, texturas, sons e outros materiais cobertos;
- distribuir versões modificadas, inclusive comercialmente.

Condições principais da GPLv2:
- manter avisos de copyright, licença e ausência de garantia;
- incluir uma cópia da GPLv2;
- identificar alterações feitas;
- ao redistribuir material modificado/coberto, cumprir as obrigações de disponibilizar o código-fonte correspondente (“preferred form for modification”) nos termos aplicáveis;
- não impor restrições adicionais aos direitos concedidos pela licença.

## O que exige cuidado

- Pacotes adicionais, mods, mapas comunitários, modelos ou sons baixados separadamente podem não ser GPL.
- Um arquivo PK3 é um contêiner ZIP: a licença precisa ser verificada dentro dele, e não presumida pelo nome do arquivo.
- A documentação do OpenArena alerta que conteúdo obtido por autodownload pode ser de terceiros e ter licenças distintas.
- O port Android PlayFDroid possui componentes de código com licenças diferentes (GPL/LGPL e possivelmente licenças de bibliotecas dependentes). A licença deve ser preservada por componente.
- Dados de Quake III Arena não são dados livres do OpenArena; não incluir nem redistribuir.

## Plano de distribuição seguro

1. Manter no Git apenas os dados GPL confirmados e os arquivos-fonte editáveis exigidos.
2. Guardar um manifesto por pacote com URL de origem, versão, licença, autoria e SHA-256.
3. Fazer auditoria de cada PK3/ZIP antes de incluí-lo.
4. Publicar nas Releases somente pacotes cuja redistribuição esteja confirmada.
5. No launcher, baixar pacotes do próprio GitHub Releases, validar SHA-256 e extrair em `baseoa/`.
6. Não incluir dados proprietários de Quake III Arena nem conteúdo de terceiros sem autorização.

## Referências consultadas

- OpenArena Android / PlayFDroid: https://github.com/PlayFDroid/openarena-android
- OpenArena engine: https://github.com/OpenArena/engine
- OpenArena gamecode: https://github.com/OpenArena/gamecode
- SUSE Package Hub — openarena-data, licença GPL-2.0+: https://packagehub.suse.com/packages/openarena-data/
- OpenArena Wiki — autodownload e licenciamento: https://openarena.fandom.com/wiki/Manual/Automatic_downloading
- ioquake3 standalone game licensing: https://github.com/OpenArena/engine

Este documento é uma síntese técnica, não um parecer jurídico. A licença efetiva de cada arquivo prevalece sobre resumos de terceiros.
