#include "pluckerchanneleditor.h"

#include <QCheckBox>
#include <QComboBox>
#include <QDialogButtonBox>
#include <QFormLayout>
#include <QLineEdit>
#include <QSpinBox>
#include <QVBoxLayout>

namespace WildPalms::PluckerPlugin {

PluckerChannelEditor::PluckerChannelEditor(PluckerChannel channel,
                                             QWidget        *parent)
    : QDialog(parent)
    , m_channel(std::move(channel))
{
    buildUi();
    loadFromChannel();
}

void PluckerChannelEditor::buildUi()
{
    setWindowTitle(tr("Plucker Channel"));
    auto *root = new QVBoxLayout(this);
    auto *form = new QFormLayout;

    m_name           = new QLineEdit(this);
    m_homeUrl        = new QLineEdit(this);
    m_maxDepth       = new QSpinBox(this);  m_maxDepth->setRange(0, 10);
    m_stayOnHost     = new QCheckBox(tr("Stay on host"), this);
    m_depthFirst     = new QCheckBox(tr("Depth-first"), this);
    m_noImages       = new QCheckBox(tr("No images"), this);
    m_bpp            = new QSpinBox(this);  m_bpp->setRange(1, 32);
    m_maxWidth       = new QSpinBox(this);  m_maxWidth->setRange(0, 9999);
    m_maxHeight      = new QSpinBox(this);  m_maxHeight->setRange(0, 9999);
    m_compression    = new QComboBox(this);
    m_compression->addItems({QStringLiteral("zlib"), QStringLiteral("none")});
    m_category       = new QLineEdit(this);
    m_updateFrequency= new QSpinBox(this);  m_updateFrequency->setRange(1, 999);
    m_updatePeriod   = new QComboBox(this);
    m_updatePeriod->addItems({QStringLiteral("hours"),
                               QStringLiteral("days"),
                               QStringLiteral("weeks"),
                               QStringLiteral("months")});
    m_updateEnabled  = new QCheckBox(tr("Update enabled"), this);

    form->addRow(tr("Name:"),               m_name);
    form->addRow(tr("Home URL:"),           m_homeUrl);
    form->addRow(tr("Max depth:"),          m_maxDepth);
    form->addRow(QString(),                 m_stayOnHost);
    form->addRow(QString(),                 m_depthFirst);
    form->addRow(QString(),                 m_noImages);
    form->addRow(tr("BPP:"),                m_bpp);
    form->addRow(tr("Max width:"),          m_maxWidth);
    form->addRow(tr("Max height:"),         m_maxHeight);
    form->addRow(tr("Compression:"),        m_compression);
    form->addRow(tr("Category:"),           m_category);
    form->addRow(tr("Update frequency:"),   m_updateFrequency);
    form->addRow(tr("Update period:"),      m_updatePeriod);
    form->addRow(QString(),                 m_updateEnabled);

    auto *buttons = new QDialogButtonBox(
        QDialogButtonBox::Ok | QDialogButtonBox::Cancel, this);
    connect(buttons, &QDialogButtonBox::accepted,
            this, [this] { writeToChannel(); accept(); });
    connect(buttons, &QDialogButtonBox::rejected, this, &QDialog::reject);

    root->addLayout(form);
    root->addWidget(buttons);
}

void PluckerChannelEditor::loadFromChannel()
{
    m_name->setText(m_channel.name);
    m_homeUrl->setText(m_channel.homeUrl);
    m_maxDepth->setValue(m_channel.maxDepth);
    m_stayOnHost->setChecked(m_channel.stayOnHost);
    m_depthFirst->setChecked(m_channel.depthFirst);
    m_noImages->setChecked(m_channel.noImages);
    m_bpp->setValue(m_channel.bpp);
    m_maxWidth->setValue(m_channel.maxWidth);
    m_maxHeight->setValue(m_channel.maxHeight);
    const int compIdx = m_compression->findText(m_channel.compression);
    m_compression->setCurrentIndex(compIdx >= 0 ? compIdx : 0);
    m_category->setText(m_channel.category);
    m_updateFrequency->setValue(m_channel.updateFrequency);
    const int periodIdx = m_updatePeriod->findText(m_channel.updatePeriod);
    m_updatePeriod->setCurrentIndex(periodIdx >= 0 ? periodIdx : 1);
    m_updateEnabled->setChecked(m_channel.updateEnabled);
}

void PluckerChannelEditor::writeToChannel()
{
    m_channel.name           = m_name->text();
    m_channel.homeUrl        = m_homeUrl->text();
    m_channel.maxDepth       = m_maxDepth->value();
    m_channel.stayOnHost     = m_stayOnHost->isChecked();
    m_channel.depthFirst     = m_depthFirst->isChecked();
    m_channel.noImages       = m_noImages->isChecked();
    m_channel.bpp            = m_bpp->value();
    m_channel.maxWidth       = m_maxWidth->value();
    m_channel.maxHeight      = m_maxHeight->value();
    m_channel.compression    = m_compression->currentText();
    m_channel.category       = m_category->text();
    m_channel.updateFrequency= m_updateFrequency->value();
    m_channel.updatePeriod   = m_updatePeriod->currentText();
    m_channel.updateEnabled  = m_updateEnabled->isChecked();
}

PluckerChannel PluckerChannelEditor::channel() const
{
    return m_channel;
}

} // namespace WildPalms::PluckerPlugin
