# Decisões de Projeto — Farmácia "Viva-Bem"

## 1. Por que a base é abstrata?

Na farmácia "Viva-Bem", não existe um "item genérico" no balcão sem categoria comercial ou regra sanitária; por isso, `calcularPrecoFinal()` e `detalhesDispensacao()` não fazem sentido na base `ItemFarmacia`. Se essas operações tivessem um corpo padrão na base (como devolver apenas o preço base sem regras), um medicamento controlado poderia ser dispensado sem a taxa de escrituração do SNGPC ou um medicamento com convênio seria cobrado sem desconto, violando as regras comerciais e regulatórias da farmácia.

## 2. Por que cada herança é da forma que é?

* **Herança pública (`MedicamentoComum`, `MedicamentoControlado` e `Dermocosmetico` derivando de `ItemFarmacia`):** todo medicamento ou dermocosmético *é um* produto comercializável da farmácia, permitindo que o balcão e a emissão de etiquetas tratem qualquer item de forma uniforme.
* **Herança múltipla (`MedicamentoControlado` derivando publicamente de `ItemFarmacia` e `ControladoAnvisa`):** além de ser um item de venda da farmácia, o medicamento controlado *cumpre* o contrato sanitário de retenção de receita e escrituração exigido pela Anvisa, sem ambiguidade ou duplicação de estado porque `ControladoAnvisa` é uma interface pura.
* **Herança privada (`EstoqueFarmacia` derivando privadamente de `std::vector<std::unique_ptr<ItemFarmacia>>`):** o estoque *é implementado com* uma lista sequencial, mas não *é* um vetor aberto ao restante do sistema; deixamos de expor operações mutáveis como `erase`, `clear`, `pop_back` e `operator[]` não-constante para impedir que código externo apague ou substitua itens no meio do estoque sem passar pelo controle de entrada e baixa da farmácia.

## 3. Quem é dono de quê?

A instância de `EstoqueFarmacia` é a única proprietária de todos os itens inseridos nela (`MedicamentoComum`, `MedicamentoControlado` e `Dermocosmetico`), destruindo-os automaticamente quando o estoque sai de escopo ao final do bloco em `main()`. No tipo, essa posse exclusiva está expressa por `std::unique_ptr<ItemFarmacia>` armazenado na coleção, garantindo a chamada polimórfica aos destrutores concretos sem nenhum `new` ou `delete` explícito.

## 4. Por que cada operador é membro ou livre?

* **`operator<<` é função livre:** o operando da esquerda é o fluxo de saída (`std::ostream`), que pertence à biblioteca padrão e não pode ser alterado para receber um método da nossa classe.
* **`operator+=` é método membro de `EstoqueFarmacia`:** o operando da esquerda é o próprio `EstoqueFarmacia` que recebe a posse do novo `std::unique_ptr<ItemFarmacia>`, alterando o acervo interno e devolvendo referência ao próprio objeto (`*this`).

---

## Registro de Uso de Assistente de IA

* **Ferramenta utilizada:** Gemini.
* **Finalidade:** auxílio na configuração do `CMakeLists.txt` com as flags do portão de avisos (`-Werror`), estruturação dos cabeçalhos em `include/farmacia/` e conferência das expressões de `<type_traits>` no `contrato.hpp`.
* **O que o assistente errou / precisou ser corrigido:** na primeira versão do `Makefile`, o assistente assumiu o comando `make` padrão de ambiente Linux, o que falhou no terminal Git Bash/MSYS2 do Windows (onde o executável instalado é `mingw32-make`). Além disso, durante a criação dos arquivos iniciais, ocorreu divergência de capitalização em `CMakelists.txt` (que quebraria a compilação em sistemas Linux case-sensitive) e troca de extensão em `medicamento_comum.hpp` dentro de `src/`, exigindo ajuste manual dos nomes e caminhos antes da validação final do portão.