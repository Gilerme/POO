#include "janela_farmacia.hpp"

#include <QHBoxLayout>
#include <QMessageBox>
#include <QString>
#include <QVBoxLayout>
#include <memory>

#include "farmacia/dermocosmetico.hpp"
#include "farmacia/dispensacao.hpp"
#include "farmacia/erros_farmacia.hpp"
#include "farmacia/medicamento_comum.hpp"
#include "farmacia/medicamento_controlado.hpp"

JanelaFarmacia::JanelaFarmacia(QWidget* parent)
    : QWidget(parent),
      listaItens_(new QListWidget(this)),
      campoCodigoConsulta_(new QLineEdit(this)),
      botaoConsultar_(new QPushButton("Consultar Preco (optional)", this)),
      labelResultadoConsulta_(new QLabel("Digite um codigo (ex.: MED-001 ou MED-999) e consulte.", this)),
      campoCodigoDispensar_(new QLineEdit(this)),
      campoDiasReceita_(new QLineEdit(this)),
      checkPossuiReceita_(new QCheckBox("Possui receita Anvisa", this)),
      botaoDispensar_(new QPushButton("Dispensar Item", this)),
      labelStatusDispensacao_(new QLabel("Pronto para triagem e dispensacao no balcao.", this)),
      labelResumoSetores_(new QLabel(this)),
      labelContadores_(new QLabel(this)) {
    setWindowTitle("Farmacia Viva-Bem - Balcao e Controle Sanitario");
    resize(820, 560);

    auto* layoutPrincipal = new QVBoxLayout(this);

    // Secao 1: Consulta rapida por codigo usando std::optional
    auto* tituloConsulta = new QLabel("<b>1. Consulta Rapida de Preco (std::optional)</b>", this);
    layoutPrincipal->addWidget(tituloConsulta);

    auto* layoutConsulta = new QHBoxLayout();
    campoCodigoConsulta_->setPlaceholderText("Codigo do item (ex.: MED-001)");
    layoutConsulta->addWidget(new QLabel("Codigo:", this));
    layoutConsulta->addWidget(campoCodigoConsulta_);
    layoutConsulta->addWidget(botaoConsultar_);
    layoutPrincipal->addLayout(layoutConsulta);
    layoutPrincipal->addWidget(labelResultadoConsulta_);

    // Secao 2: Acervo polimorfico em QListWidget
    auto* tituloEstoque = new QLabel("<b>2. Itens Disponiveis no Estoque</b>", this);
    layoutPrincipal->addWidget(tituloEstoque);
    layoutPrincipal->addWidget(listaItens_);

    // Secao 3: Dispensacao usando std::variant + excecoes ErroFarmacia
    auto* tituloDispensacao = new QLabel("<b>3. Dispensacao no Balcao (std::variant e Excecoes)</b>", this);
    layoutPrincipal->addWidget(tituloDispensacao);

    auto* layoutDispensacao = new QHBoxLayout();
    campoCodigoDispensar_->setPlaceholderText("Codigo (ex.: CTL-002)");
    campoDiasReceita_->setPlaceholderText("Dias emissao (ex.: 2)");
    campoDiasReceita_->setText("0");

    layoutDispensacao->addWidget(new QLabel("Codigo:", this));
    layoutDispensacao->addWidget(campoCodigoDispensar_);
    layoutDispensacao->addWidget(new QLabel("Dias receita:", this));
    layoutDispensacao->addWidget(campoDiasReceita_);
    layoutDispensacao->addWidget(checkPossuiReceita_);
    layoutDispensacao->addWidget(botaoDispensar_);
    layoutPrincipal->addLayout(layoutDispensacao);
    layoutPrincipal->addWidget(labelStatusDispensacao_);

    // Secao 4: Resumos via if constexpr (AcervoFarmacia<T>) e contadores CRTP
    auto* tituloIndicadores = new QLabel("<b>4. Indicadores do Nucleo (Templates e CRTP)</b>", this);
    layoutPrincipal->addWidget(tituloIndicadores);
    layoutPrincipal->addWidget(labelResumoSetores_);
    layoutPrincipal->addWidget(labelContadores_);

    // Conexoes modernas com ponteiro-para-membro (B4)
    connect(botaoConsultar_, &QPushButton::clicked,
            this, &JanelaFarmacia::aoConsultarPreco);
    connect(botaoDispensar_, &QPushButton::clicked,
            this, &JanelaFarmacia::aoDispensarItem);
    connect(listaItens_, &QListWidget::currentRowChanged,
            this, &JanelaFarmacia::aoSelecionarItem);

    carregarDadosIniciais();
    atualizarPaineis();
}

void JanelaFarmacia::carregarDadosIniciais() {
    estoque_ += std::make_unique<MedicamentoComum>(
        "MED-001", "Dipirona 1g", "Medley", 10.00, "1 comp. de 6/6h", 0.10);
    estoque_ += std::make_unique<MedicamentoControlado>(
        "CTL-002", "Amoxicilina 500mg", "Eurofarma", 34.00,
        "Amoxicilina tri-hidratada", "Antimicrobiano RDC 471", 2.50);
    estoque_ += std::make_unique<Dermocosmetico>(
        "DRM-003", "Protetor Solar Facial", "La Roche-Posay", 89.90,
        "Pele oleosa", 60);
    estoque_ += std::make_unique<MedicamentoComum>(
        "MED-004", "Paracetamol 750mg", "Eurofarma", 12.50,
        "1 comp. de 8/8h", 0.20);

    livroSngpc_ += std::make_unique<MedicamentoControlado>(
        "CTL-005", "Azitromicina 500mg", "Medley", 42.00,
        "Azitromicina di-hidratada", "Antimicrobiano RDC 471", 2.50);
}

void JanelaFarmacia::atualizarPaineis() {
    listaItens_->clear();
    for (const auto& item : estoque_) {
        const QString linha = QString("[%1] %2 (%3) — Preco final: R$ %4 | %5")
                                  .arg(QString::fromStdString(item->codigo()))
                                  .arg(QString::fromStdString(item->nome()))
                                  .arg(QString::fromStdString(item->fabricante()))
                                  .arg(item->calcularPrecoFinal(), 0, 'f', 2)
                                  .arg(QString::fromStdString(item->detalhesDispensacao()));
        listaItens_->addItem(linha);
    }

    const QString resumoGeral = QString::fromStdString(estoque_.gerarResumoSetor());
    const QString resumoControlados = QString::fromStdString(livroSngpc_.gerarResumoSetor());
    labelResumoSetores_->setText(resumoGeral + "\n" + resumoControlados);

    const int vivosTotais = MedicamentoComum::vivos
                          + MedicamentoControlado::vivos
                          + Dermocosmetico::vivos;
    const int criadosTotais = MedicamentoComum::criados
                            + MedicamentoControlado::criados
                            + Dermocosmetico::criados;

    labelContadores_->setText(
        QString("Contadores CRTP -> Comum(vivos=%1, criados=%2) | "
                "Controlado(vivos=%3, criados=%4) | "
                "Dermocosmetico(vivos=%5, criados=%6) | Total vivos=%7")
            .arg(MedicamentoComum::vivos)
            .arg(MedicamentoComum::criados)
            .arg(MedicamentoControlado::vivos)
            .arg(MedicamentoControlado::criados)
            .arg(Dermocosmetico::vivos)
            .arg(Dermocosmetico::criados)
            .arg(vivosTotais));
    static_cast<void>(criadosTotais);
}

void JanelaFarmacia::aoSelecionarItem(int linha) {
    if (linha < 0) {
        return;
    }

    int indiceAtual = 0;
    for (const auto& item : estoque_) {
        if (indiceAtual == linha) {
            const QString codigo = QString::fromStdString(item->codigo());
            campoCodigoConsulta_->setText(codigo);
            campoCodigoDispensar_->setText(codigo);
            break;
        }
        ++indiceAtual;
    }
}

void JanelaFarmacia::aoConsultarPreco() {
    const std::string codigo = campoCodigoConsulta_->text().trimmed().toStdString();
    const auto precoOpt = estoque_.consultarPrecoPorCodigo(codigo);

    if (precoOpt.has_value()) {
        labelResultadoConsulta_->setText(
            QString("Consulta [%1]: Preco final = R$ %2")
                .arg(QString::fromStdString(codigo))
                .arg(*precoOpt, 0, 'f', 2));
    } else {
        labelResultadoConsulta_->setText(
            QString("Consulta [%1]: Item nao encontrado no estoque (std::nullopt — ausencia normal).")
                .arg(QString::fromStdString(codigo)));
    }
}

void JanelaFarmacia::aoDispensarItem() {
    const std::string codigo = campoCodigoDispensar_->text().trimmed().toStdString();
    const bool possuiReceita = checkPossuiReceita_->isChecked();

    bool conversaoOk = false;
    const int diasReceita = campoDiasReceita_->text().trimmed().toInt(&conversaoOk);
    if (!conversaoOk) {
        QMessageBox::warning(this, "Entrada Invalida",
                             "Informe um numero inteiro valido para os dias desde a emissao da receita.");
        return;
    }

    // 1. Triagem sem excecao via std::variant (E3/E4)
    const auto triagem = validarDispensacao(estoque_, codigo, possuiReceita, diasReceita);
    if (const auto* motivo = std::get_if<MotivoRecusa>(&triagem)) {
        labelStatusDispensacao_->setText(
            QString("Triagem (variant) recusada: %1")
                .arg(QString::fromStdString(std::string(descrever(*motivo)))));
    }

    // 2. Efetivacao obrigatoria via excecao ErroFarmacia + QMessageBox (B5/C4)
    try {
        const ComprovanteDispensacao comp =
            exigirDispensacao(estoque_, codigo, possuiReceita, diasReceita);

        const QString msg = QString("Dispensacao aprovada: [%1] %2 | Cobrado: R$ %3 | Receita retida: %4")
                                .arg(QString::fromStdString(comp.codigoItem))
                                .arg(QString::fromStdString(comp.nomeItem))
                                .arg(comp.valorCobrado, 0, 'f', 2)
                                .arg(comp.receitaRetida ? "Sim" : "Nao");
        labelStatusDispensacao_->setText(msg);
    } catch (const ErroItemIndisponivel& e) {
        QMessageBox::warning(
            this,
            "Item Indisponivel",
            QString("Falha de disponibilidade (codigo %1):\n%2")
                .arg(e.codigoConsulta())
                .arg(QString::fromStdString(e.what())));
    } catch (const ErroPrescricaoInvalida& e) {
        QMessageBox::warning(
            this,
            "Prescricao Invalida",
            QString("Falha sanitaria (motivo %1):\n%2")
                .arg(e.codigoMotivo())
                .arg(QString::fromStdString(e.what())));
    }
}
