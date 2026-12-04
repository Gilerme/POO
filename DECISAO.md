# Decisões de Projeto — Farmácia "Viva-Bem"

## 1. Por que a base é abstrata?

Na farmácia "Viva-Bem", não existe um "item genérico" no balcão sem categoria comercial ou regra sanitária; por isso, `calcularPrecoFinal()` e `detalhesDispensacao()` não fazem sentido na base `ItemFarmacia`. Se essas operações tivessem um corpo padrão na base (como devolver apenas o preço base sem regras), um medicamento controlado poderia ser dispensado sem a taxa de escrituração do SNGPC ou um medicamento com convênio seria cobrado sem desconto, violando as regras comerciais e regulatórias da farmácia.

## 2. Por que cada herança é da forma que é?

* **Herança pública (`MedicamentoComum`, `MedicamentoControlado` e `Dermocosmetico` derivando de `ItemFarmacia`):** todo medicamento ou dermocosmético *é um* produto comercializável da farmácia, permitindo que o balcão e a emissão de etiquetas tratem qualquer item de forma uniforme.
* **Herança múltipla (`MedicamentoControlado` derivando publicamente de `ItemFarmacia` e `ControladoAnvisa`):** além de ser um item de venda da farmácia, o medicamento controlado *cumpre* o contrato sanitário de retenção de receita e escrituração exigido pela Anvisa, sem ambiguidade ou duplicação de estado porque `ControladoAnvisa` é uma interface pura.
* **Herança privada (`AcervoFarmacia<T>` derivando privadamente de `std::vector<std::unique_ptr<T>>`):** o acervo *é implementado com* uma lista sequencial, mas não *é* um vetor aberto ao restante do sistema; deixamos de expor operações mutáveis como `erase`, `clear`, `pop_back` e `operator[]` não-constante para impedir que código externo apague ou substitua itens no meio do estoque sem passar pelo controle de entrada e baixa da farmácia.

## 3. Quem é dono de quê?

A instância de `EstoqueFarmacia` (`AcervoFarmacia<ItemFarmacia>`) é a única proprietária de todos os itens inseridos nela (`MedicamentoComum`, `MedicamentoControlado` e `Dermocosmetico`), destruindo-os automaticamente quando o estoque sai de escopo ao final do bloco em `main()`. No tipo, essa posse exclusiva está expressa por `std::unique_ptr<T>` armazenado na coleção, garantindo a chamada polimórfica aos destrutores concretos sem nenhum `new` ou `delete` explícito.

## 4. Por que cada operador é membro ou livre?

* **`operator<<` é função livre:** o operando da esquerda é o fluxo de saída (`std::ostream`), que pertence à biblioteca padrão e não pode ser alterado para receber um método da nossa classe.
* **`operator+=` é método membro de `AcervoFarmacia<T>`:** o operando da esquerda é o próprio acervo que recebe a posse do novo `std::unique_ptr<T>`, alterando a coleção interna e devolvendo referência ao próprio objeto (`*this`).

---

# Decisões de Projeto — Unidade III

## 5. Por que a sua classe virou um template?

Sem o template `AcervoFarmacia<T>`, seria necessário duplicar a estrutura de coleção encapsulada com posse exclusiva (`std::vector<std::unique_ptr<...>>`) e controle de inserção para manter separadamente o estoque geral de venda no balcão (`EstoqueFarmacia` para `ItemFarmacia`) e o livro de escrituração sanitária da Anvisa (`LivroControlados` para `ControladoAnvisa`). Da mesma forma, o template CRTP `ContadorInstancias<T>` eliminou a repetição idêntica dos membros estáticos `vivos` e `criados` e dos incrementos/decrementos nos construtores e destrutores de `MedicamentoComum`, `MedicamentoControlado` e `Dermocosmetico`.

## 6. Qual a razão de domínio de cada restrição?

* **`!std::is_pointer_v<T> && !std::is_reference_v<T>`:** o acervo da farmácia assume a propriedade exclusiva de cada produto ou registro sanitário via `std::unique_ptr<T>`; instanciar com ponteiro bruto ou referência faria o acervo guardar apenas endereços não gerenciados, deixando os itens sem dono real.
* **`std::has_virtual_destructor_v<T>`:** o acervo armazena especializações polimórficas (como `MedicamentoControlado` ou `Dermocosmetico`) através do tipo base `ItemFarmacia` ou `ControladoAnvisa`; sem destrutor virtual em `T`, a baixa ou destruição do acervo causaria comportamento indefinido e vazamento de recursos das classes derivadas.

## 7. Por que cada operação de erro tem a forma que tem?

* **`std::optional<double>` (`consultarPrecoPorCodigo`):** na consulta rápida de preço no balcão, perguntar por um código que não está no estoque é uma resposta normal ("item não encontrado"), permitindo que o atendente siga o atendimento sem tratar como falha grave.
* **`std::variant<ComprovanteDispensacao, MotivoRecusa>` (`validarDispensacao`):** durante a triagem no balcão, quem chama precisa saber exatamente *por que* a dispensação foi recusada (`ItemNaoEncontrado`, `ReceitaObrigatoriaAusente`, `ReceitaVencida` ou `DataEmissaoInvalida`) para orientar o paciente a buscar a receita ou corrigir o pedido.
* **Exceção `ErroFarmacia` (`exigirDispensacao`):** quando o sistema exige a efetivação obrigatória de uma dispensação já autorizada e encontra impedimento, não há comprovante válido a devolver, então o desenrolar da pilha via `ErroItemIndisponivel` (acesso) ou `ErroPrescricaoInvalida` (conteúdo) interrompe a operação.

## 8. Por que a base do CRTP não é virtual, e por que o construtor é protegido?

`ContadorInstancias<T>` não é uma interface polimórfica de domínio — ninguém manipula um medicamento através de um ponteiro `ContadorInstancias*` —, portanto declarar destrutor virtual adicionaria o custo de uma *vtable* desnecessária em cada objeto. O construtor, o construtor de cópia e o destrutor são `protected` para impedir que código externo instancie ou destrua um contador isolado fora de uma entidade concreta da farmácia (`MedicamentoComum`, `MedicamentoControlado` ou `Dermocosmetico`).

---

## O que o compilador disse (Quebras Deliberadas — V1)

### Quebra 1 — Instanciar `AcervoFarmacia<int>`
Disparou o segundo `static_assert` do template (`std::has_virtual_destructor_v<T>`):

```text
/home/guilhermeribeiro/Documentos/POO/include/farmacia/acervo_farmacia.hpp: In instantiation of ‘class AcervoFarmacia<int>’:
/home/guilhermeribeiro/Documentos/POO/src/main.cpp:49:29:   required from here
   49 |         AcervoFarmacia<int> testeInvalido;
      |                             ^~~~~~~~~~~~~
/home/guilhermeribeiro/Documentos/POO/include/farmacia/acervo_farmacia.hpp:24:24: error: static assertion failed: AcervoFarmacia<T> exige destrutor virtual em T para destruir itens polimorficos da farmacia com seguranca
   24 |     static_assert(std::has_virtual_destructor_v<T>,
      |                   ~~~~~^~~~~~~~~~~~~~~~~~~~~~~~~~~
  • ‘int’ does not have a virtual destructor
```

### Quebra 2 — Trocar `if constexpr` por `if` comum em `gerarResumoSetor()`
Sem `if constexpr`, o compilador avalia ambos os ramos e falha porque `ItemFarmacia` não possui `exigeRetencaoReceita()` e `ControladoAnvisa` não possui `calcularPrecoFinal()`:

```text
/home/guilhermeribeiro/Documentos/POO/include/farmacia/acervo_farmacia.hpp: In instantiation of ‘std::string AcervoFarmacia<T>::gerarResumoSetor() const [with T = ItemFarmacia; std::string = std::__cxx11::basic_string<char>]’:
/home/guilhermeribeiro/Documentos/POO/src/main.cpp:85:46:   required from here
   85 |               << estoque.gerarResumoSetor() << '\n';
      |                  ~~~~~~~~~~~~~~~~~~~~~~~~^~
/home/guilhermeribeiro/Documentos/POO/include/farmacia/acervo_farmacia.hpp:79:27: error: ‘class ItemFarmacia’ has no member named ‘exigeRetencaoReceita’
   79 |             if (item->exigeRetencaoReceita()) {
      |                 ~~~~~~^~~~~~~~~~~~~~~~~~~~
/home/guilhermeribeiro/Documentos/POO/include/farmacia/acervo_farmacia.hpp: In instantiation of ‘std::string AcervoFarmacia<T>::gerarResumoSetor() const [with T = ControladoAnvisa; std::string = std::__cxx11::basic_string<char>]’:
/home/guilhermeribeiro/Documentos/POO/src/main.cpp:87:49:   required from here
   87 |               << livroSngpc.gerarResumoSetor() << '\n';
      |                  ~~~~~~~~~~~~~~~~~~~~~~~~~~~^~
/home/guilhermeribeiro/Documentos/POO/include/farmacia/acervo_farmacia.hpp:72:32: error: ‘class ControladoAnvisa’ has no member named ‘calcularPrecoFinal’
   72 |                 total += item->calcularPrecoFinal();
      |                          ~~~~~~^~~~~~~~~~~~~~~~~~
```

### Quebra 3 — Novo valor em `enum class MotivoRecusa` sem tratar no `switch`
O portão de avisos (`-Werror=switch`) bloqueou a compilação ao encontrar `EstoqueInsuficiente` sem `case` correspondente em `descrever()`:

```text
/home/guilhermeribeiro/Documentos/POO/src/dispensacao.cpp: In function ‘std::string_view descrever(MotivoRecusa)’:
/home/guilhermeribeiro/Documentos/POO/src/dispensacao.cpp:6:12: error: enumeration value ‘EstoqueInsuficiente’ not handled in switch [-Werror=switch]
    6 |     switch (motivo) {
      |            ^
cc1plus: all warnings being treated as errors
```

---

## Registro de Uso de Assistente de IA

* **Ferramenta utilizada:** Gemini.
* **Finalidade:** configuração do `CMakeLists.txt` com as flags de `-Werror`, estruturação dos cabeçalhos em `include/farmacia/`, generalização do acervo com `AcervoFarmacia<T>` e `ContadorInstancias<T>` (CRTP), desenho da hierarquia de exceções sem membro `std::string` e conferência das expressões de `<type_traits>` no `contrato.hpp`.
* **O que o assistente errou / precisou ser corrigido:** na primeira versão do `Makefile` (Unidade II), o assistente assumiu o comando `make` de ambiente Linux enquanto o projeto ainda estava no Git Bash/MSYS2 do Windows (onde o executável era `mingw32-make`), além de ter ocorrido divergência de capitalização em `CMakelists.txt` e troca de extensão em `medicamento_comum.hpp` dentro de `src/`. Na Unidade III, durante a execução manual da terceira quebra deliberada, foi necessário corrigir a vírgula ausente após o último enumerador de `MotivoRecusa` para que o `g++` avaliasse o `switch` e emitisse `[-Werror=switch]`.