# Sistema de Controle da Farmácia "Viva-Bem"

Este projeto dá continuidade ao domínio da **Farmácia Comunitária "Viva-Bem"**, iniciado na Unidade I, evoluindo o controle de estoque de medicamentos para uma arquitetura polimórfica em C++17. O sistema modela diferentes categorias de produtos comercializados na farmácia — medicamentos de venda livre ou tarja vermelha, medicamentos controlados sujeitos à retenção de receita e escrituração no SNGPC, e dermocosméticos — aplicando regras próprias de precificação e dispensação sanitária para cada tipo.

A organização do código separa os cabeçalhos em `include/farmacia/` das implementações em `src/`, compiladas como uma biblioteca estática (`farmacia_lib`) sob um portão rigoroso de avisos (`-Wall -Wextra -Wpedantic` e `-Werror`). O estoque gerencia o ciclo de vida dos itens com posse exclusiva (`std::unique_ptr`), exposição controlada da coleção por herança privada e verificação estática de contratos arquiteturais via `static_assert`.

---

## Como Compilar e Executar

O projeto utiliza **CMake** (3.16+) e um **Makefile** com quatro alvos principais (no Windows com MSYS2/MinGW, utilize `mingw32-make` no lugar de `make`):

```bash
make           # Configura o CMake e compila a biblioteca e o executavel
make roda      # Compila e executa a demonstracao do sistema
make verifica  # Compila com -Werror, executa e valida que a ultima linha e vivos=0
make limpa     # Remove o diretorio build/
```

---

## Hierarquia de Classes

| Classe | Arquivo (`include/farmacia/`) | Papel no Domínio | Forma de Herança |
| :--- | :--- | :--- | :--- |
| `ItemFarmacia` | `item_farmacia.hpp` | **Base abstrata (R5/R11):** define atributos comuns (`codigo`, `nome`, `fabricante`, `precoBase`), a moldura não-virtual `formatarEtiqueta()` e as operações puras `calcularPrecoFinal()` e `detalhesDispensacao()`. | Classe base abstrata (não copiável, destrutor virtual) |
| `ControladoAnvisa` | `controlado_anvisa.hpp` | **Interface pura (R6):** estabelece o contrato regulatório de retenção de receita e tipo de receituário exigido pela Anvisa, sem estado próprio. | Interface pura (zero atributos, destrutor virtual) |
| `MedicamentoComum` | `medicamento_comum.hpp` | **Concreta (R7):** representa medicamentos comuns com posologia e cálculo de desconto de convênio sobre o preço base. | Herança **pública** de `ItemFarmacia` (`final`) |
| `MedicamentoControlado` | `medicamento_controlado.hpp` | **Concreta com contrato sanitário (R7/R8):** representa antimicrobianos e psicotrópicos com princípio ativo, lista Anvisa e taxa de escrituração SNGPC. | Herança **múltipla pública** de `ItemFarmacia` e `ControladoAnvisa` (`final`) |
| `Dermocosmetico` | `dermocosmetico.hpp` | **Concreta (R7/R10):** representa itens de cuidado dermatológico com indicação de pele e fator de proteção solar (FPS). | Herança **pública** de `ItemFarmacia` (`final`) |
| `EstoqueFarmacia` | `estoque_farmacia.hpp` | **Coleção encapsulada (R9/R12):** gerencia o acervo de itens da farmácia com posse exclusiva e cálculo do valor total do estoque. | Herança **privada** de `std::vector<std::unique_ptr<ItemFarmacia>>` |

---

## Saída de Execução (`make roda`)

```text
=== 1. o acervo polimorfico ===
[MED-001] Dipirona 1g (Medley)
  Preco base: R$ 10.00 | Preco final: R$ 9.00
  Dispensacao: Venda livre/tarja vermelha | Posologia: 1 comp. de 6/6h | Desconto convenio: 10%
[CTL-002] Amoxicilina 500mg (Eurofarma)
  Preco base: R$ 34.00 | Preco final: R$ 36.50
  Dispensacao: Retencao de receita Anvisa (Antimicrobiano RDC 471) | Principio ativo: Amoxicilina tri-hidratada | Taxa SNGPC: R$ 2.50
[DRM-003] Protetor Solar Facial (La Roche-Posay)
  Preco base: R$ 89.90 | Preco final: R$ 89.90
  Dispensacao: Dermocosmetico | Indicacao: Pele oleosa | FPS 60
=== 2. os operadores ===
Item adicionado via operator+=:
[MED-004] Paracetamol 750mg (Eurofarma)
  Preco base: R$ 12.50 | Preco final: R$ 10.00
  Dispensacao: Venda livre/tarja vermelha | Posologia: 1 comp. de 8/8h | Desconto convenio: 20%
Total no estoque: 4 itens | Valor total: R$ 145.40

=== 3. os contadores ===
dentro do escopo: vivos=4 criados=4
depois do escopo: vivos=0 criados=4
vivos=0
```