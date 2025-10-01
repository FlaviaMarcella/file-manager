# Exemplo de Uso da Nova Estrutura

## Estrutura Organizada

Agora o projeto está organizado de forma profissional:

```
GerenciadorArquivos/
├── 📂 src/                    # 🎯 CÓDIGO-FONTE
│   ├── main.c                 # Programa principal
│   ├── test_completo.c        # Testes independentes
│   ├── test_gerenciador.c     # Testes modulares
│   └── gerenciador.h          # Definições e protótipos
├── 📂 output/                 # 🎯 EXECUTÁVEIS
│   ├── main.exe               # Programa compilado
│   └── test_completo.exe      # Testes compilados
├── 📂 .vscode/                # Configurações do editor
│   └── tasks.json             # Tasks integradas
├── Makefile                   # Sistema de build
└── README.md                  # Documentação
```

## Comandos Rápidos

### 🔨 Desenvolvimento:
```bash
# Compilar tudo
make windows

# Executar testes
make test-windows

# Executar programa
make run-windows

# Limpar builds
make clean
```

### 📝 Edição de Código:
- Todos os arquivos .c e .h estão em `src/`
- Use seu editor favorito para editar em `src/`
- Execute `make windows` para recompilar

### 🧪 Adicionar Novos Testes:
1. Edite `src/test_completo.c`
2. Adicione sua função de teste
3. Compile com `make windows`
4. Execute com `make test-windows`

## Vantagens da Nova Estrutura

✅ **Organização**: Código separado dos executáveis
✅ **Profissional**: Estrutura padrão da indústria
✅ **Facilidade**: Makefile automatizado
✅ **Limpeza**: `make clean` não afeta código-fonte
✅ **Escalabilidade**: Fácil adicionar novos módulos em `src/`