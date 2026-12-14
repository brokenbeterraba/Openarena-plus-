# Plano de implementação e validação — OpenArena Plus

Este documento é um contrato de engenharia para evitar que uma versão incompleta seja distribuída como pronta. O objetivo é uma versão Android com menus de configurações organizados em abas, editor nativo de controles e atualização segura dos dados do jogo.

## 1. Regras de segurança do projeto

- Não substituir a branch principal nem publicar Release enquanto os gates obrigatórios não passarem.
- Toda alteração de C/C++ deve manter sincronizadas as cópias `engine/code` e `vm/code` quando ambas implementarem a mesma UI.
- Não adicionar controles visuais sem mapear o controle a uma Cvar existente ou a uma API Android/engine real.
- Não declarar funcionalidade como concluída apenas porque a tela compila ou aparece.
- Preservar a tela principal atual: Mods, Configurações, Multiplayer, Um jogador e Sair.
- Performance é uma categoria interna de Gráficos, nunca uma aba principal independente.
- Não modificar arquivos de dados originais em tempo de atualização. Instalar em diretório temporário e trocar somente após validar.

## 2. Arquitetura de configurações

### Abas superiores
- Gráficos
- Controles
- Áudio
- Interface
- Jogo
- Acessibilidade
- Rede

As abas devem caber em telas estreitas com rolagem horizontal. Cada aba mantém categorias internas em painel lateral/rolável e conteúdo em painel próprio. O layout deve adaptar-se a retrato e paisagem, sem depender de coordenadas absolutas da tela.

### Gráficos
- Categorias: Geral, Tela e resolução, Qualidade, Iluminação/efeitos, Desempenho.
- Presets: Padrão e Desempenho máximo.
- Desempenho máximo deve alterar apenas Cvars confirmadas no código do renderer/engine.
- LOD e qualidade de textura devem usar níveis graduados; valores baixos devem corresponder a menor custo visual.
- FPS, FOV, filtro, resolução, fullscreen, iluminação e efeitos só aparecem quando há implementação real.
- Não prometer redução de qualidade de áudio no preset gráfico; isso pertence a Áudio.

### Controles
- Categoria inicial: Layout / Editor.
- Editor é uma camada Android nativa sobre a superfície do jogo, não um menu Quake desenhado no framebuffer.
- Durante a edição, o overlay consome todos os eventos de toque; nenhum evento deve chegar ao jogo.
- Edição em cópia temporária. Confirmar valida e grava; Cancelar, Back, interrupção ou encerramento inesperado descartam a cópia.
- Reutilizar `Globals.ScreenKbControlsLayout`, `Globals.ScreenKbControlsShown` e o formato de persistência existente; não criar segundo armazenamento concorrente.
- Coordenadas normalizadas em relação ao canvas lógico 800×480; conversão validada para retrato/paisagem e diferentes proporções.
- Recursos previstos: arrastar, selecionar, redimensionar, transparência, visibilidade, área do joystick, pré-visualização, restaurar padrão e perfis Default/Compact/Custom.
- Sensibilidade, mira e HUD só podem alterar configurações realmente consumidas pelo input/engine. Cada eixo e modo precisa de caminho de ida e volta testado.

## 3. Roteiro técnico com gates

### Fase A — Auditoria e baseline
1. Registrar SHA da branch e estado da PR.
2. Confirmar arquivos de origem, symlinks, LFS e submódulos.
3. Gerar inventário das Cvars de vídeo/áudio e localizar registro, leitura e uso.
4. Rastrear o ciclo de desenho, hit-test, eventos e persistência dos controles touch.
5. Executar build sem alterações para distinguir falhas preexistentes.
**Gate:** baseline reproduzível e causa de falha documentada.

### Fase B — Pipeline de build
1. Instalar/selecionar NDK por versão explícita.
2. Não substituir ferramentas GNU do runner com PATH do NDK; adicionar toolchain ao PATH sem ocultar utilitários do sistema.
3. Inicializar Git LFS e validar hashes dos PK3 antes de empacotar.
4. Falhar imediatamente quando faltar SDK, NDK, arquivo de dados ou APK.
5. Fazer verificação de alinhamento ELF/ZIP e assinatura.
**Gate:** APK de teste gerado e verificável em CI.

### Fase C — Menus e opções reais
1. Corrigir o menu raiz de configurações sem alterar o menu principal.
2. Implementar navegação de abas e categorias com foco/controle touch/teclado.
3. Unificar Gráficos e Performance.
4. Mapear cada opção a Cvars confirmadas e testar leitura inicial + gravação.
5. Sincronizar engine e VM.
**Gate:** todas as opções mostradas alteram o estado real e persistem após reiniciar.

### Fase D — Editor Android de controles
1. Criar ponte explícita entre menu do jogo e MainActivity.
2. Criar overlay Android sobre a superfície GL com interceptação total de toque.
3. Criar cópia temporária do layout e editor de seleção/arraste/redimensionamento.
4. Validar limites, dimensões mínimas, áreas sobrepostas e coordenadas inválidas.
5. Confirmar com commit atômico e persistência existente; cancelar sem mutação.
6. Testar retorno ao jogo, rotação, pausa, retomada e encerramento durante edição.
**Gate:** nenhuma interação acidental com o jogo durante edição; Confirm persiste e Cancelar restaura exatamente o layout anterior.

### Fase E — Dados e atualizações
1. Criar pacote separado `openarena-data.zip` com estrutura `baseoa/` e manifesto versionado.
2. Calcular SHA-256 por arquivo e do pacote; incluir origem/licenças.
3. Consultar a Release mais recente sem bloquear o início offline.
4. Baixar para temporário, validar tamanho, checksum e conteúdo ZIP (sem path traversal).
5. Extrair para diretório novo e trocar diretório ativo de forma atômica; manter backup até validar.
6. Se rede, download, hash ou extração falhar, preservar dados locais e iniciar offline.
7. Não baixar novamente quando a versão/hash local já corresponder ao manifesto.
**Gate:** atualização nova, sem atualização, rede ausente, arquivo corrompido e falta de espaço testados.

### Fase F — Release
1. Release só é publicada por tag de versão após build e verificações bem-sucedidas.
2. Anexar APK e `openarena-data.zip` com checksums.
3. Não publicar APK sem dados correspondentes nem dados sem manifesto.
4. Registrar commit, versão do app, versão dos dados, ABI e resultado dos gates.
**Gate:** links de download públicos, arquivos não vazios e checksums reproduzíveis.

## 4. Matriz mínima de testes

| Área | Cenários obrigatórios |
|---|---|
| Build | CI limpo; NDK selecionado; APK presente; alinhamento; assinatura |
| Menus | retrato/paisagem; tela estreita; navegação; foco; retorno |
| Gráficos | valor inicial; alteração; persistência; Cvar suportada |
| Controles | toque bloqueado; arrastar; redimensionar; Confirm; Cancelar; rotação; reinício |
| Dados | instalação limpa; atualização; offline; hash inválido; ZIP inválido; pouco espaço |
| Compatibilidade | Android 10 e 12; aparelho de entrada; renderer suportado |

## 5. Estado atual conhecido (14/12/2026)

- PR #1 está aberta em rascunho.
- A branch `feature/modern-settings-categories` ainda contém uma página Performance separada, contrária ao desenho final.
- A execução de CI #49416725483 falhou durante a configuração/prebuild de OpenSSL, antes da compilação do APK. Nenhum APK foi produzido por essa execução.
- Não há Release publicada no repositório.
- A implementação do editor nativo e o fluxo de atualização segura ainda precisam ser concluídos e testados.
