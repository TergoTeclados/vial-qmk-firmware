#!/bin/bash
# Script para otimizar configuracoes do Git no repositorio vial-qmk-firmware (Linux / macOS / MSYS2)
# Reduz drasticamente o tempo de git status, commit, fetch e push sem alterar o historico do Git.
#
# Uso:
#   ./setup-git-optimizations.sh              # Aplica otimizacoes + sparse-checkout (apenas keyboards/tergo_sofle)
#   ./setup-git-optimizations.sh --no-sparse  # Aplica apenas otimizacoes do Git, mantendo todos os teclados
#   ./setup-git-optimizations.sh --restore-all # Desativa o sparse-checkout e restaura todos os teclados

set -u

NO_SPARSE=false
RESTORE_ALL=false

for arg in "$@"; do
    case "$arg" in
        --no-sparse)
            NO_SPARSE=true
            ;;
        --restore-all)
            RESTORE_ALL=true
            ;;
        -h|--help)
            echo "Uso: $0 [--no-sparse | --restore-all]"
            exit 0
            ;;
    esac
done

echo "Aplicando otimizacoes do Git para melhor performance..."

# Verifica se estamos na raiz de um repositorio Git
if [ ! -d .git ]; then
    echo "ERRO: Este diretorio nao e a raiz de um repositorio Git!"
    echo "Execute este script na raiz do repositorio."
    exit 1
fi

if [ "$RESTORE_ALL" = true ]; then
    echo ""
    echo "Desativando sparse-checkout e restaurando todos os arquivos de keyboards/..."
    git sparse-checkout disable
    exit $?
fi

echo ""
echo "1) Configurando otimizacoes locais do Git..."

apply_cfg() {
    if git config --local "$1" "$2"; then
        echo "  [OK] $1 = $2"
    else
        echo "  [AVISO] Nao foi possivel configurar $1"
    fi
}

apply_cfg feature.manyFiles true
apply_cfg core.preloadindex true
apply_cfg core.untrackedCache true
apply_cfg submodule.recurse false
apply_cfg status.submoduleSummary false
apply_cfg diff.ignoreSubmodules dirty
apply_cfg fetch.recurseSubmodules false
apply_cfg push.recurseSubmodules no
apply_cfg fetch.parallel 0
apply_cfg gc.auto 256

# Recursos especificos por plataforma (built-in fsmonitor / fscache)
case "$(uname -s)" in
    Darwin*)
        apply_cfg core.fsmonitor true
        ;;
    MINGW*|MSYS*|CYGWIN*)
        apply_cfg core.fscache true
        apply_cfg core.fsmonitor true
        ;;
esac

if [ "$NO_SPARSE" = false ]; then
    echo ""
    echo "2) Ativando sparse-checkout (mantem core do QMK + keyboards/tergo_sofle)..."
    if git sparse-checkout set --cone --sparse-index \
           .github .vscode builddefs data docs drivers \
           keyboards/tergo_sofle \
           layouts lib platforms quantum tests tmk_core users util; then
        echo "  [OK] sparse-checkout ativo (outros ~2.000 teclados ocultos localmente, sem alterar commits)."
        echo "       Para consultar outro teclado: git sparse-checkout add keyboards/<nome>"
        echo "       Para restaurar todos:         ./setup-git-optimizations.sh --restore-all"
    else
        echo "  [AVISO] Nao foi possivel aplicar sparse-checkout (verifique se ha arquivos modificados)."
    fi
fi

echo ""
echo "3) Gerando indices de aceleracao (commit-graph e multi-pack-index)..."
git commit-graph write --reachable --changed-paths 2>/dev/null && echo "  [OK] commit-graph atualizado"
git multi-pack-index write 2>/dev/null && echo "  [OK] multi-pack-index atualizado"
git maintenance start 2>/dev/null && echo "  [OK] git maintenance agendado em segundo plano"

echo ""
echo "Otimizacoes aplicadas com sucesso!"
echo "Teste agora com: git status"
