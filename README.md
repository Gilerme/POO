# Sistema de Controle da Farmácia "Viva-Bem"

Este projeto modela o controle de estoque e dispensação da **Farmácia Comunitária "Viva-Bem"** em C++17, evoluindo desde a hierarquia polimórfica da Unidade II até uma arquitetura genérica e segura contra falhas na Unidade III. O sistema classifica os produtos da farmácia — medicamentos comuns, medicamentos controlados sujeitos à retenção de receita e escrituração no SNGPC, e dermocosméticos — aplicando regras próprias de precificação, validação sanitária e emissão de etiquetas.

A organização separa os cabeçalhos em `include/farmacia/` das implementações em `src/`, compiladas como biblioteca estática (`farmacia_lib`) sob o portão de avisos (`-Wall -Wextra -Wpedantic` e `-Werror`). Na Unidade III, o acervo foi generalizado no template `AcervoFarmacia<T>` com restrições `static_assert` e despacho em tempo de compilação via `if constexpr`, a contagem de instâncias passou a usar CRTP (`ContadorInstancias<T>`), e as falhas de balcão passaram a ser expressas por `std::optional`, `std::variant` e pela hierarquia de exceções `ErroFarmacia`.

---

## Como Compilar e Executar

O projeto utiliza **CMake** (3.16+) e um **Makefile** com quatro alvos principais:

```bash
make           # Configura o CMake e compila a biblioteca e o executavel
make roda      # Compila e executa a demonstracao completa do sistema
make verifica  # Compila com -Werror, executa e valida que a ultima linha e vivos=0
make limpa     # Remove o diretorio build/
```

---

## Hierarquia de Classes e Templates

| Componente | Arquivo (`include/farmacia/`) | Papel no Domínio | Mecanismo / Herança |
| :--- | :--- | :--- | :--- |
| `ItemFarmacia` | `item_farmacia.hpp` | **Base abstrata (R5/R11):** define atributos comuns (`codigo`, `nome`, `fabricante`, `precoBase`), a moldura não-virtual `formatarEtiqueta()` e as operações puras `calcularPrecoFinal()` e `detalhesDispensacao()`. | Classe base abstrata (não copiável, destrutor virtual) |
| `ControladoAnvisa` | `controlado_anvisa.hpp` | **Interface pura (R6):** estabelece o contrato regulatório de retenção de receita e tipo de receituário exigido pela Anvisa, sem estado próprio. | Interface pura (zero atributos, destrutor virtual) |
| `ContadorInstancias<T>` | `contador_instancias.hpp` | **Base CRTP (T4):** contabiliza `vivos` e `criados` separadamente por tipo concreto, sem sobrecarga de *vtable*. | Template CRTP com construtor e destrutor protegidos |
| `MedicamentoComum` | `medicamento_comum.hpp` | **Concreta (R7):** representa medicamentos comuns com posologia e cálculo de desconto de convênio sobre o preço base. | Herança **pública** de `ItemFarmacia` e `ContadorInstancias<MedicamentoComum>` (`final`) |
| `MedicamentoControlado` | `medicamento_controlado.hpp` | **Concreta com contrato sanitário (R7/R8):** representa antimicrobianos e psicotrópicos com princípio ativo, lista Anvisa e taxa SNGPC. | Herança **múltipla pública** de `ItemFarmacia`, `ControladoAnvisa` e CRTP (`final`) |
| `Dermocosmetico` | `dermocosmetico.hpp` | **Concreta (R7/R10):** representa itens de cuidado dermatológico com indicação de pele e fator de proteção solar (FPS). | Herança **pública** de `ItemFarmacia` e `ContadorInstancias<Dermocosmetico>` (`final`) |
| `AcervoFarmacia<T>` | `acervo_farmacia.hpp` | **Coleção genérica (R9/T1–T3/E2):** gerencia acervos com posse exclusiva (`EstoqueFarmacia` e `LivroControlados`), `static_assert` de domínio, `if constexpr` e consulta por `std::optional`. | Template com herança **privada** de `std::vector<std::unique_ptr<T>>` |
| `ErroFarmacia` (e folhas) | `erros_farmacia.hpp` | **Hierarquia de exceções (E1):** especializa `ErroPrescricaoInvalida` (conteúdo) e `ErroItemIndisponivel` (acesso) sem atributos `std::string`. | Derivação pública de `std::runtime_error` |
| `validarDispensacao` / `exigirDispensacao` | `dispensacao.hpp` | **Validação e par de promessas (E3/E4):** avalia regras sanitárias via `std::variant<ComprovanteDispensacao, MotivoRecusa>` e reutiliza a mesma lógica na versão que lança exceção. | Funções livres de domínio com `enum class` |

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