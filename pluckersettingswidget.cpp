#include "pluckersettingswidget.h"

#include <QHBoxLayout>
#include <QHeaderView>
#include <QPushButton>
#include <QTreeWidget>
#include <QVBoxLayout>

#include "pluckerbackendplugin.h"
#include "pluckerchannel.h"
#include "pluckerchanneleditor.h"

namespace WildPalms::PluckerPlugin {

PluckerSettingsWidget::PluckerSettingsWidget(PluckerBackendPlugin *plugin,
                                                 QWidget               *parent)
    : QWidget(parent)
    , m_plugin(plugin)
{
    auto *root = new QVBoxLayout(this);
    root->setContentsMargins(0, 0, 0, 0);

    m_list = new QTreeWidget(this);
    m_list->setHeaderLabels({tr("Name"), tr("Home URL"), tr("Last Fetched")});
    m_list->setRootIsDecorated(false);
    m_list->setAlternatingRowColors(true);
    m_list->header()->setStretchLastSection(true);
    connect(m_list, &QTreeWidget::itemSelectionChanged,
            this, &PluckerSettingsWidget::onSelectionChanged);
    root->addWidget(m_list, 1);

    auto *btnRow = new QHBoxLayout;
    m_addBtn  = new QPushButton(tr("Add..."), this);
    m_editBtn = new QPushButton(tr("Edit..."), this);
    m_remBtn  = new QPushButton(tr("Remove"), this);
    btnRow->addWidget(m_addBtn);
    btnRow->addWidget(m_editBtn);
    btnRow->addWidget(m_remBtn);
    btnRow->addStretch();
    root->addLayout(btnRow);

    connect(m_addBtn, &QPushButton::clicked, this, &PluckerSettingsWidget::onAdd);
    connect(m_editBtn,&QPushButton::clicked, this, &PluckerSettingsWidget::onEdit);
    connect(m_remBtn, &QPushButton::clicked, this, &PluckerSettingsWidget::onRemove);

    rebuildList();
    onSelectionChanged();
}

void PluckerSettingsWidget::rebuildList()
{
    m_list->clear();
    if (!m_plugin) return;
    for (const auto &ch : m_plugin->channels()) {
        auto *item = new QTreeWidgetItem(m_list);
        item->setText(0, ch.name);
        item->setText(1, ch.homeUrl);
        item->setText(2, ch.lastFetched.isValid()
                            ? ch.lastFetched.toString(Qt::ISODate)
                            : tr("never"));
        item->setData(0, Qt::UserRole, ch.id);
    }
}

void PluckerSettingsWidget::onAdd()
{
    PluckerChannelEditor dlg(PluckerChannel{}, this);
    if (dlg.exec() == QDialog::Accepted) {
        auto channels = m_plugin->channels();
        channels.append(dlg.channel());
        m_plugin->setChannels(channels);
        rebuildList();
        Q_EMIT settingsChanged();
    }
}

void PluckerSettingsWidget::onEdit()
{
    auto *item = m_list->currentItem();
    if (!item) return;
    const QString id = item->data(0, Qt::UserRole).toString();
    auto channels = m_plugin->channels();
    for (int i = 0; i < channels.size(); ++i) {
        if (channels[i].id != id) continue;
        PluckerChannelEditor dlg(channels[i], this);
        if (dlg.exec() == QDialog::Accepted) {
            channels[i] = dlg.channel();
            m_plugin->setChannels(channels);
            rebuildList();
            Q_EMIT settingsChanged();
        }
        return;
    }
}

void PluckerSettingsWidget::onRemove()
{
    auto *item = m_list->currentItem();
    if (!item) return;
    const QString id = item->data(0, Qt::UserRole).toString();
    auto channels = m_plugin->channels();
    channels.removeIf([&id](const PluckerChannel &c) { return c.id == id; });
    m_plugin->setChannels(channels);
    rebuildList();
    Q_EMIT settingsChanged();
}

void PluckerSettingsWidget::onSelectionChanged()
{
    const bool has = m_list->currentItem() != nullptr;
    m_editBtn->setEnabled(has);
    m_remBtn->setEnabled(has);
}

} // namespace WildPalms::PluckerPlugin
