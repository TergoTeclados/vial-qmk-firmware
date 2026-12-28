# Vial QMK Firmware - Tergo Teclados

## Visão geral

Esta é a pasta do código-fonte do _firmware_ dos teclados da Tergo Teclados.

Caso queira baixar a versão mais recente do _firmware_, visite os releases [clicando aqui](https://github.com/TergoTeclados/vial-qmk-firmware/releases).

Caso tenha chegado aqui por acidente, visite a [documentação oficial do Tergo Sofle](https://github.com/TergoTeclados/Tergo-Sofle-Documentation).

## Sobre este repositório

Este repositório é um fork do [Vial QMK Firmware](https://github.com/vial-kb/vial-qmk), que é um fork do [QMK Firmware](https://github.com/qmk/qmk_firmware).

As customizações do Tergo Sofle ficam principalmente em [keyboards/tergo_sofle](keyboards/tergo_sofle/), com alguns ajustes pontuais no núcleo do firmware para recursos específicos do teclado.

## Compilar na nuvem (GitHub Actions - sem instalar nada)

Você pode compilar o firmware automaticamente na nuvem usando o próprio GitHub:

1. Faça um **Fork** deste repositório para a sua conta no GitHub.
2. Na aba **Actions** do seu fork, habilite os workflows (caso o GitHub peça confirmação).
3. Edite os arquivos em `keyboards/tergo_sofle/` (pode ser direto pelo navegador ou pelo seu computador) e faça **commit/push**.
4. O workflow **Build Tergo Sofle Firmware** compila automaticamente as versões **Internacional (ANSI)** e **ABNT2** em cerca de 1 a 2 minutos.
5. Abra a execução concluída na aba **Actions** e baixe o pacote com os arquivos `.uf2` na seção **Artifacts**.

*(Também é possível disparar o build manualmente pela aba **Actions** > **Build Tergo Sofle Firmware** > **Run workflow**, escolhendo versão e padrão de layout.)*

## Configuração local (opcional)

### Otimizações do Git (Recomendado)

Por ser um fork completo do QMK, este repositório contém milhares de outros teclados e vários submódulos, o que pode deixar comandos como `git status`, `git commit`, `git fetch` e `git push` lentos. Após clonar, execute o script de otimização na raiz do repositório:

**Windows (PowerShell):**
```powershell
.\setup-git-optimizations.ps1
```

**Linux/Mac:**
```bash
./setup-git-optimizations.sh
```

Estes scripts configuram otimizações locais do Git (`fsmonitor`, cache de arquivos, ignorar varredura de submódulos e manutenção em segundo plano) e ativam o `sparse-checkout` para ocultar localmente os outros ~2.000 teclados em `keyboards/` (mantendo o núcleo do QMK e `keyboards/tergo_sofle`, sem alterar o histórico do Git).

- Para consultar outro teclado temporariamente: `git sparse-checkout add keyboards/<nome>`
- Para restaurar todos os teclados: `.\setup-git-optimizations.ps1 -RestoreAll` (ou `./setup-git-optimizations.sh --restore-all`)
- Para aplicar apenas as otimizações do Git sem `sparse-checkout`: passe `-NoSparse` (ou `--no-sparse`)

## Como modificar código-fonte

Visite a [documentação de como modificar o código-fonte](https://github.com/TergoTeclados/Tergo-Sofle-Documentation/blob/main/guias/COMO_MODIFICAR_CODIGO_FONTE.md).

## Contribua e monitore issues

Com foco em transparência e em crescer uma comunidade, abrimos o código e as issues ao público!

Monitore funcionalidades que pretendemos adicionar ao Tergo Sofle na aba de [issues](https://github.com/TergoTeclados/vial-qmk-firmware/issues).

### Contribua!

Se você desenvolve software e gostaria de se aventurar com funcionalidades, nossa comunidade ficaria muito grata caso possa contribuir em resolver issues ou compartilhar o que criou!

## Mantenedores

A Tergo Teclados possui uma equipe super dedicada, porém pequena.Mas que busca dar o máximo possível de suporte.

### Busque por conteúdos do QMK

[Este trecho da documentação](https://github.com/TergoTeclados/Tergo-Sofle-Documentation/blob/main/guias/COMO_MODIFICAR_CODIGO_FONTE.md#se-aventure-na-documenta%C3%A7%C3%A3o-e-nos-f%C3%B3runs) te indica diversas fontes de como modificar e trabalhar com o código para que você se aventure.
