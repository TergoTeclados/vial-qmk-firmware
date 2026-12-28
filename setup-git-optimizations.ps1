# Script para otimizar configuracoes do Git no repositorio vial-qmk-firmware (Windows / PowerShell)
# Reduz drasticamente o tempo de git status, commit, fetch e push sem alterar o historico do Git.
#
# Uso:
#   .\setup-git-optimizations.ps1              # Aplica otimizacoes + sparse-checkout (apenas keyboards/tergo_sofle)
#   .\setup-git-optimizations.ps1 -NoSparse    # Aplica apenas otimizacoes do Git, mantendo todos os teclados
#   .\setup-git-optimizations.ps1 -RestoreAll  # Desativa o sparse-checkout e restaura todos os teclados em keyboards/

param(
    [switch]$NoSparse,
    [switch]$RestoreAll
)

Write-Host "Aplicando otimizacoes do Git para melhor performance..." -ForegroundColor Cyan

# Verifica se estamos na raiz de um repositorio Git
if (-not (Test-Path .git)) {
    Write-Host "ERRO: Este diretorio nao e a raiz de um repositorio Git!" -ForegroundColor Red
    Write-Host "Execute este script na raiz do repositorio." -ForegroundColor Yellow
    exit 1
}

if ($RestoreAll) {
    Write-Host "`nDesativando sparse-checkout e restaurando todos os arquivos de keyboards/..." -ForegroundColor Yellow
    git sparse-checkout disable
    if ($LASTEXITCODE -eq 0) {
        Write-Host "  [OK] Todos os teclados restaurados no diretorio de trabalho." -ForegroundColor Green
    }
    exit $LASTEXITCODE
}

Write-Host "`n1) Configurando otimizacoes locais do Git..." -ForegroundColor Green

$configs = @(
    @("feature.manyFiles", "true"),
    @("core.preloadindex", "true"),
    @("core.untrackedCache", "true"),
    @("core.fscache", "true"),
    @("core.fsmonitor", "true"),
    @("submodule.recurse", "false"),
    @("status.submoduleSummary", "false"),
    @("diff.ignoreSubmodules", "dirty"),
    @("fetch.recurseSubmodules", "false"),
    @("push.recurseSubmodules", "no"),
    @("fetch.parallel", "0"),
    @("gc.auto", "256")
)

foreach ($item in $configs) {
    $key = $item[0]
    $val = $item[1]
    git config --local $key $val
    if ($LASTEXITCODE -eq 0) {
        Write-Host "  [OK] $key = $val" -ForegroundColor Gray
    } else {
        Write-Host "  [AVISO] Nao foi possivel configurar $key" -ForegroundColor Yellow
    }
}

if (-not $NoSparse) {
    Write-Host "`n2) Ativando sparse-checkout (mantem core do QMK + keyboards/tergo_sofle)..." -ForegroundColor Green
    git sparse-checkout set --cone --sparse-index `
        .github .vscode builddefs data docs drivers `
        keyboards/tergo_sofle `
        layouts lib platforms quantum tests tmk_core users util

    if ($LASTEXITCODE -eq 0) {
        Write-Host "  [OK] sparse-checkout ativo (outros ~2.000 teclados ocultos localmente, sem alterar commits)." -ForegroundColor Gray
        Write-Host "       Para consultar outro teclado: git sparse-checkout add keyboards/<nome>" -ForegroundColor DarkGray
        Write-Host "       Para restaurar todos:         .\setup-git-optimizations.ps1 -RestoreAll" -ForegroundColor DarkGray
    } else {
        Write-Host "  [AVISO] Nao foi possivel aplicar sparse-checkout (verifique se ha arquivos modificados)." -ForegroundColor Yellow
    }
}

Write-Host "`n3) Gerando indices de aceleracao (commit-graph e multi-pack-index)..." -ForegroundColor Green
git commit-graph write --reachable --changed-paths 2>$null
if ($LASTEXITCODE -eq 0) {
    Write-Host "  [OK] commit-graph atualizado" -ForegroundColor Gray
}
git multi-pack-index write 2>$null
if ($LASTEXITCODE -eq 0) {
    Write-Host "  [OK] multi-pack-index atualizado" -ForegroundColor Gray
}
git maintenance start 2>$null
if ($LASTEXITCODE -eq 0) {
    Write-Host "  [OK] git maintenance agendado em segundo plano" -ForegroundColor Gray
}

Write-Host "`nOtimizacoes aplicadas com sucesso!" -ForegroundColor Green
Write-Host "Teste agora com: git status" -ForegroundColor Cyan
