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

## O que o compilador disse (Quebras Deliberadas — Unidade III)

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

# Decisões de Projeto — Exercício Final (Interface Gráfica Qt 6)

## 9. Como foi feita a separação entre núcleo e interface gráfica?

Toda a lógica de domínio da farmácia permanece isolada na biblioteca estática `farmacia_lib` (`include/farmacia/` e `src/*.cpp`), utilizando exclusivamente tipos da biblioteca padrão C++17 (`std::string`, `std::string_view`, `std::optional`, `std::variant`, `std::unique_ptr`). Os ficheiros do Qt 6 ficam confinados em `src/gui/` (`JanelaFarmacia` e `main_gui.cpp`) e são ligados apenas ao executável `farmacia_gui`. A conversão entre `QString` (da camada visual) e `std::string` (do domínio) ocorre exclusivamente nos *slots* de `JanelaFarmacia`, permitindo compilar o executável de terminal (`farmacia`) em servidores ou ambientes sem bibliotecas gráficas por meio de `-DCOM_GUI=OFF` no `CMakeLists.txt` (que evita até a chamada a `find_package(Qt6)`).

## 10. Como funciona a árvore de posse de memória no Qt 6?

Na interface gráfica coexistem dois modelos distintos e complementares de gestão de ciclo de vida:
* **Itens de domínio (`EstoqueFarmacia` e `LivroControlados`):** continuam geridos por posse exclusiva via `std::unique_ptr<T>` dentro de `AcervoFarmacia<T>`, destruídos automaticamente quando `JanelaFarmacia` (alocada na *stack* em `main_gui.cpp`) sai de escopo ao encerrar o `app.exec()`.
* **Widgets e layouts do Qt (`QLabel`, `QLineEdit`, `QPushButton`, `QListWidget`, `QCheckBox`, `QVBoxLayout`, `QHBoxLayout`):** seguem a árvore de posse pai-filho de `QObject`. Ao passar `this` como pai no construtor (ou ao adicionar sub-layouts a `layoutPrincipal`), `JanelaFarmacia` assume a responsabilidade de destruir todos os seus widgets filhos em cascata no destrutor de `QWidget`, dispensando `delete` manual ou `std::unique_ptr` para elementos visuais.

## 11. Por que usar `connect` com ponteiro-para-membro em vez das macros `SIGNAL()`/`SLOT()`?

A sintaxe moderna `connect(emissor, &Classe::sinal, receptor, &Classe::slot)` resolve os endereços das funções em tempo de compilação e verifica estaticamente (via `std::enable_if` e `type_traits` internos do Qt) se os argumentos emitidos pelo sinal são compatíveis com os parâmetros esperados pelo *slot*. Qualquer divergência de assinatura ou erro de digitação no nome do método interrompe imediatamente a compilação, em vez de falhar silenciosamente apenas durante a execução do programa.

---

## O que o compilador disse (Quebras Deliberadas — Final / Qt 6)

### Quebra 1 — Desligar `CMAKE_AUTOMOC` com `Q_OBJECT` ativo em `JanelaFarmacia`
Sem o `moc` gerar os metadados e a *vtable* exigidos pela macro `Q_OBJECT`, o *linker* (`ld`) falhou com referências indefinidas:

```text
[100%] Linking CXX executable farmacia_gui
/usr/bin/ld.bfd: CMakeFiles/farmacia_gui.dir/src/gui/main_gui.cpp.o: na função "JanelaFarmacia::~JanelaFarmacia()":
main_gui.cpp:(.text._ZN14JanelaFarmaciaD2Ev[_ZN14JanelaFarmaciaD5Ev]+0xd): referência não definida para "vtable for JanelaFarmacia"
/usr/bin/ld.bfd: main_gui.cpp:(.text._ZN14JanelaFarmaciaD2Ev[_ZN14JanelaFarmaciaD5Ev]+0x19): referência não definida para "vtable for JanelaFarmacia"
/usr/bin/ld.bfd: CMakeFiles/farmacia_gui.dir/src/gui/janela_farmacia.cpp.o: na função "JanelaFarmacia::JanelaFarmacia(QWidget*)":
janela_farmacia.cpp:(.text+0x5b): referência não definida para "vtable for JanelaFarmacia"
/usr/bin/ld.bfd: janela_farmacia.cpp:(.text+0x6a): referência não definida para "vtable for JanelaFarmacia"
collect2: error: ld returned 1 exit status
```

### Quebra 2 — Incluir `#include <QString>` dentro do núcleo (`src/item_farmacia.cpp`)
Como `farmacia_lib` não está ligada a `Qt6::Widgets`, o pré-processador bloqueia imediatamente qualquer dependência de Qt no núcleo:

```text
[  6%] Building CXX object CMakeFiles/farmacia_lib.dir/src/item_farmacia.cpp.o
/home/guilhermeribeiro/Documentos/POO/src/item_farmacia.cpp:2:10: fatal error: QString: Arquivo ou diretório inexistente
    2 | #include <QString>
      |          ^~~~~~~~~
compilation terminated.
```

### Quebra 3 — Ligar sinal e *slot* com assinaturas incompatíveis no `connect` moderno
Ao ligar `&QLineEdit::textChanged` (`const QString&`) a `&JanelaFarmacia::aoSelecionarItem` (`int`), a verificação de tipos do Qt 6 bloqueou a compilação via `std::enable_if`:

```text
/usr/include/qt6/QtCore/qobject.h:274:64:
  274 |             QtPrivate::makeCallableObject<Func1>(std::forward<Func2>(slot)),
      |             ~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~^~
  • required from here
/home/guilhermeribeiro/Documentos/POO/src/gui/janela_farmacia.cpp:75:12:
   75 |     connect(campoCodigoConsulta_, &QLineEdit::textChanged,
      |     ~~~~~~~^~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~
   76 |             this, &JanelaFarmacia::aoSelecionarItem);
      |             ~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~
  • error: no type named ‘type’ in ‘struct std::enable_if<false, QtPrivate::QSlotObjectBase*>’
```

---

## Registro de Uso de Assistente de IA

* **Ferramenta utilizada:** Gemini.
* **Finalidade:** configuração do `CMakeLists.txt` com portão `-Werror` e opção condicional `COM_GUI`, estruturação da hierarquia polimórfica, templates (`AcervoFarmacia<T>` e `ContadorInstancias<T>`), hierarquia de exceções sem `std::string`, implementação da janela `JanelaFarmacia` em Qt 6 Widgets e configuração do `compile_commands.json` para o IntelliSense.
* **O que o assistente errou / precisou ser corrigido:** na Unidade II, a primeira versão do `Makefile` assumiu `make` em vez de `mingw32-make` no Windows, além de divergir na capitalização de `CMakelists.txt` e na extensão de `medicamento_comum.hpp`. Na Unidade III, faltou a vírgula após `DataEmissaoInvalida = 4` ao testar a quebra do `enum class`. No Exercício Final (Qt 6), ao orientar a execução dos comandos de compilação após criar `src/gui/janela_farmacia.cpp`, foi necessário voltar o diretório de trabalho do terminal de `src/gui/` para a raiz `POO/` para localizar o `Makefile`, além de ajustar manualmente um erro de digitação (`ampoCodigoConsulta_`) durante a terceira quebra deliberada.