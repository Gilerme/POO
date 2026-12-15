# Sistema de Controle da Farmácia "Viva-Bem"

Este projeto modela o controle de estoque e dispensação da **Farmácia Comunitária "Viva-Bem"** em C++17, combinando polimorfismo, programação genérica com templates, tratamento explícito de falhas e uma **interface gráfica em Qt 6 Widgets** totalmente desacoplada do núcleo de domínio.

A arquitetura divide o sistema em duas camadas:
* **Núcleo (`farmacia_lib`):** biblioteca estática independente de Qt (`include/farmacia/` e `src/*.cpp`) que implementa os produtos da farmácia (`MedicamentoComum`, `MedicamentoControlado`, `Dermocosmetico`), o acervo genérico `AcervoFarmacia<T>` com restrições `static_assert` e `if constexpr`, a contagem CRTP (`ContadorInstancias<T>`), a consulta por `std::optional` e a validação/dispensação via `std::variant` e exceções `ErroFarmacia`.
* **Interfaces de Utilizador:** dois executáveis compilados no mesmo projeto sob o portão rigoroso de avisos (`-Wall -Wextra -Wpedantic` e `-Werror`) — a demonstração de terminal (`farmacia`) e a aplicação gráfica (`farmacia_gui`, escrita programaticamente em Qt 6 Widgets sem ficheiros `.ui`).

---

## Como Compilar e Executar

O projeto utiliza **CMake** (3.16+), **Qt 6 Widgets** e um **Makefile** na raiz:

```bash
make           # Configura o CMake e compila farmacia_lib, farmacia e farmacia_gui
make roda      # Compila e executa a demonstracao de terminal
make roda-gui  # Compila e abre a janela grafica Qt 6 da Farmacia Viva-Bem
make verifica  # Compila com -Werror, executa o terminal e valida que a ultima linha e vivos=0
make limpa     # Remove o diretorio build/
```

### Compilação Apenas com Terminal (Sem Qt 6)

Para compilar o núcleo e o executável de terminal em ambientes sem Qt 6 instalado (sem sequer invocar `find_package(Qt6)`):

```bash
cmake -B build -DCOM_GUI=OFF
cmake --build build
./build/farmacia
```

---

## Componentes do Sistema

| Componente | Localização | Papel no Domínio | Mecanismo / Herança |
| :--- | :--- | :--- | :--- |
| `ItemFarmacia` | `include/farmacia/item_farmacia.hpp` | **Base abstrata:** define atributos comuns, `formatarEtiqueta()` e as operações puras `calcularPrecoFinal()` e `detalhesDispensacao()`. | Classe base abstrata (não copiável, destrutor virtual) |
| `ControladoAnvisa` | `include/farmacia/controlado_anvisa.hpp` | **Interface pura:** contrato regulatório de retenção de receita e tipo de receituário Anvisa. | Interface pura (zero atributos, destrutor virtual) |
| `ContadorInstancias<T>` | `include/farmacia/contador_instancias.hpp` | **Base CRTP:** contabiliza `vivos` e `criados` por tipo concreto sem sobrecarga de *vtable*. | Template CRTP com construtor e destrutor protegidos |
| `MedicamentoComum` | `include/farmacia/medicamento_comum.hpp` | **Concreta:** medicamento de venda livre/tarja vermelha com posologia e desconto de convênio. | Herança **pública** de `ItemFarmacia` e CRTP (`final`) |
| `MedicamentoControlado` | `include/farmacia/medicamento_controlado.hpp` | **Concreta com contrato sanitário:** antimicrobiano/psicotrópico com princípio ativo, lista Anvisa e taxa SNGPC. | Herança **múltipla pública** de `ItemFarmacia`, `ControladoAnvisa` e CRTP (`final`) |
| `Dermocosmetico` | `include/farmacia/dermocosmetico.hpp` | **Concreta:** produto dermatológico com indicação de pele e FPS. | Herança **pública** de `ItemFarmacia` e CRTP (`final`) |
| `AcervoFarmacia<T>` | `include/farmacia/acervo_farmacia.hpp` | **Coleção genérica:** gerencia `EstoqueFarmacia` e `LivroControlados` com posse exclusiva, `static_assert`, `if constexpr` e `std::optional`. | Template com herança **privada** de `std::vector<std::unique_ptr<T>>` |
| `ErroFarmacia` (e folhas) | `include/farmacia/erros_farmacia.hpp` | **Hierarquia de exceções:** especializa `ErroPrescricaoInvalida` e `ErroItemIndisponivel` sem atributos `std::string`. | Derivação pública de `std::runtime_error` |
| `validarDispensacao` / `exigirDispensacao` | `include/farmacia/dispensacao.hpp` | **Validação e par de promessas:** triagem via `std::variant<ComprovanteDispensacao, MotivoRecusa>` e efetivação com exceções. | Funções livres de domínio com `enum class` |
| `JanelaFarmacia` | `src/gui/janela_farmacia.hpp` | **Interface gráfica Qt 6:** integra consulta por `std::optional`, lista do estoque (`QListWidget`), triagem e dispensação com `QMessageBox` e indicadores CRTP/`if constexpr`. | Herança **pública** de `QWidget` com `Q_OBJECT` e layouts aninhados |

---

## Saída de Execução do Terminal (`make roda`)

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

=== 4. os templates ===
Instancia 1 (EstoqueFarmacia): Balcao comercial: 4 itens | Valor total: R$ 145.40
Instancia 2 (LivroControlados): Escrituracao SNGPC: 1 registros | Receitas retidas: 1
Contadores CRTP separados -> MedicamentoComum(vivos=2, criados=2) | MedicamentoControlado(vivos=2, criados=2) | Dermocosmetico(vivos=1, criados=1)

=== 5. os erros ===
E3 (validarDispensacao - 1 aprovada e 4 recusadas):
  [MED-001] APROVADO -> Dipirona 1g | R$ 9.00
  [MED-999] RECUSADO -> Item nao encontrado no estoque da farmacia
  [CTL-002] RECUSADO -> Medicamento controlado exige retencao de receita Anvisa
  [CTL-002] RECUSADO -> Receita vencida (prazo sanitario de 10 dias excedido)
  [CTL-002] RECUSADO -> Data de emissao da receita invalida (dias negativos)
E2 (optional consulta MED-999): nullopt (ausencia normal)
E4 (par de promessas com mesma entrada 'CTL-002' sem receita):
  validarDispensacao -> devolveu motivo: Medicamento controlado exige retencao de receita Anvisa
  exigirDispensacao  -> lancou ErroPrescricaoInvalida (codigo=2): Prescricao invalida [motivo 2]: Medicamento controlado exige retencao de receita Anvisa
depois do escopo: vivos=0 criados=5
vivos=0
```