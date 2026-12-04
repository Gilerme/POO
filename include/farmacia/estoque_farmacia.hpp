#ifndef FARMACIA_ESTOQUE_FARMACIA_HPP
#define FARMACIA_ESTOQUE_FARMACIA_HPP

#include "farmacia/acervo_farmacia.hpp"
#include "farmacia/controlado_anvisa.hpp"
#include "farmacia/item_farmacia.hpp"

using EstoqueFarmacia = AcervoFarmacia<ItemFarmacia>;
using LivroControlados = AcervoFarmacia<ControladoAnvisa>;

#endif