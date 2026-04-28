#ifndef PLUCKERSETTINGSWIDGET_H
#define PLUCKERSETTINGSWIDGET_H

#include <QWidget>

class QPushButton;
class QTreeWidget;
class QTreeWidgetItem;

namespace WildPalms::PluckerPlugin {

class PluckerBackendPlugin;

class PluckerSettingsWidget : public QWidget
{
    Q_OBJECT
public:
    PluckerSettingsWidget(PluckerBackendPlugin *plugin,
                          QWidget               *parent = nullptr);

Q_SIGNALS:
    void settingsChanged();

private:
    void rebuildList();
    void onAdd();
    void onEdit();
    void onRemove();
    void onSelectionChanged();

    PluckerBackendPlugin *m_plugin = nullptr;
    QTreeWidget          *m_list   = nullptr;
    QPushButton          *m_addBtn = nullptr;
    QPushButton          *m_editBtn= nullptr;
    QPushButton          *m_remBtn = nullptr;
};

} // namespace WildPalms::PluckerPlugin

#endif // PLUCKERSETTINGSWIDGET_H
