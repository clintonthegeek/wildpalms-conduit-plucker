#ifndef PLUCKERSETTINGSWIDGET_H
#define PLUCKERSETTINGSWIDGET_H

#include <QWidget>

namespace WildPalms::PluckerPlugin {

class PluckerBackendPlugin;

class PluckerSettingsWidget : public QWidget
{
    Q_OBJECT
public:
    PluckerSettingsWidget(PluckerBackendPlugin *plugin, QWidget *parent = nullptr);
};

} // namespace WildPalms::PluckerPlugin

#endif // PLUCKERSETTINGSWIDGET_H
