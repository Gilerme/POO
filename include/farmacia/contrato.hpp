#ifndef FARMACIA_CONTRATO_HPP
#define FARMACIA_CONTRATO_HPP

#include <memory>
#include <type_traits>
#include <vector>

#include "farmacia/acervo_farmacia.hpp"
#include "farmacia/contador_instancias.hpp"
#include "farmacia/controlado_anvisa.hpp"
#include "farmacia/dermocosmetico.hpp"
#include "farmacia/erros_farmacia.hpp"
#include "farmacia/estoque_farmacia.hpp"
#include "farmacia/item_farmacia.hpp"
#include "farmacia/medicamento_comum.hpp"
#include "farmacia/medicamento_controlado.hpp"

// --- Unidade II ---
static_assert(std::is_abstract_v<ItemFarmacia>,
              "ItemFarmacia deve ser uma classe base abstrata");
static_assert(std::has_virtual_destructor_v<ItemFarmacia>,
              "ItemFarmacia deve possuir destrutor virtual");
static_assert(!std::is_copy_constructible_v<ItemFarmacia> &&
              !std::is_copy_assignable_v<ItemFarmacia>,
              "ItemFarmacia nao pode ser copiavel por valor");
static_assert(std::is_abstract_v<ControladoAnvisa> &&
              sizeof(ControladoAnvisa) == sizeof(void*),
              "ControladoAnvisa deve ser interface pura sem atributos");
static_assert(!std::is_abstract_v<MedicamentoComum> &&
              std::is_final_v<MedicamentoComum>,
              "MedicamentoComum deve ser concreta e marcada como final");
static_assert(!std::is_abstract_v<MedicamentoControlado> &&
              std::is_final_v<MedicamentoControlado>,
              "MedicamentoControlado deve ser concreta e marcada como final");
static_assert(!std::is_abstract_v<Dermocosmetico> &&
              std::is_final_v<Dermocosmetico>,
              "Dermocosmetico deve ser concreta e marcada como final");
static_assert(std::is_convertible_v<MedicamentoComum*, ItemFarmacia*>,
              "MedicamentoComum deve converter para ItemFarmacia (heranca publica)");
static_assert(std::is_base_of_v<ItemFarmacia, MedicamentoControlado> &&
              std::is_convertible_v<MedicamentoControlado*, ItemFarmacia*>,
              "MedicamentoControlado deve derivar publicamente de ItemFarmacia");
static_assert(std::is_base_of_v<ControladoAnvisa, MedicamentoControlado> &&
              std::is_convertible_v<MedicamentoControlado*, ControladoAnvisa*>,
              "MedicamentoControlado deve derivar publicamente de ControladoAnvisa");
static_assert(std::is_base_of_v<std::vector<std::unique_ptr<ItemFarmacia>>, EstoqueFarmacia>,
              "EstoqueFarmacia deve derivar do conteiner std::vector<std::unique_ptr<ItemFarmacia>>");
static_assert(!std::is_convertible_v<EstoqueFarmacia*, std::vector<std::unique_ptr<ItemFarmacia>>*>,
              "EstoqueFarmacia usa heranca privada e nao pode converter para o conteiner base");

// --- Unidade III ---
static_assert(!std::is_same_v<EstoqueFarmacia, LivroControlados>,
              "EstoqueFarmacia e LivroControlados devem ser tipos distintos sem parentesco");
static_assert(!std::has_virtual_destructor_v<ContadorInstancias<MedicamentoComum>>,
              "Base CRTP nao deve pagar destrutor virtual");
static_assert(!std::is_default_constructible_v<ContadorInstancias<MedicamentoComum>>,
              "Construtor da base CRTP deve ser protegido");
static_assert(std::is_base_of_v<std::runtime_error, ErroFarmacia> &&
              std::is_base_of_v<ErroFarmacia, ErroPrescricaoInvalida> &&
              std::is_base_of_v<ErroFarmacia, ErroItemIndisponivel>,
              "Hierarquia de excecoes da farmacia deve derivar de std::runtime_error");

#endif