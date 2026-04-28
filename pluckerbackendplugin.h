#ifndef PLUCKERBACKENDPLUGIN_H
#define PLUCKERBACKENDPLUGIN_H

#include <QJsonObject>
#include <QList>
#include <QObject>

#include <core/ibackendplugin.h>

#include "pluckerchannel.h"

namespace WildPalms::PluckerPlugin {

class PluckerBlobBackend;
class PluckerFetcher;

class PluckerBackendPlugin : public QObject, public WildPalms::IBackendPlugin
{
    Q_OBJECT
    Q_INTERFACES(WildPalms::IBackendPlugin)

public:
    explicit PluckerBackendPlugin(QObject *parent = nullptr);
    ~PluckerBackendPlugin() override;

    // ===== IPlugin =====
    QString pluginId()    const override { return QStringLiteral("plucker"); }
    QString displayName() const override { return QStringLiteral("Plucker"); }
    QString description() const override
    { return QStringLiteral("Fetch web content as Palm Plucker documents"); }
    QString version()     const override { return QStringLiteral("2.0.0"); }
    QIcon   icon()        const override;

    bool        hasSettings()                          const override { return true; }
    QWidget    *createSettingsWidget(QWidget *parent)        override;
    void        loadSettings(const QJsonObject &settings)    override;
    QJsonObject saveSettings()                         const override;

    // ===== IBackendPlugin =====
    QStringList claimedDatabases() const override { return {}; }
    ProvidedBackends createBackends(Kalburator::Sync::ISyncHost *host,
                                     PalmDeviceConnection         *device) override;

    bool hasMainView() const override { return false; }

    QStringList runBefore() const override { return {}; }
    QStringList runAfter()  const override
    {
        return { QStringLiteral("memo"),
                 QStringLiteral("calendar"),
                 QStringLiteral("todo"),
                 QStringLiteral("contacts"),
                 QStringLiteral("webcalendar") };
    }

    // Test/UI accessors.
    QList<PluckerChannel> channels() const { return m_channels; }
    void setChannels(QList<PluckerChannel> channels);

private:
    QByteArray loadViewerPrc(const QString &filename) const;

    QList<PluckerChannel>  m_channels;
    PluckerFetcher        *m_fetcher = nullptr;
    PluckerBlobBackend    *m_backend = nullptr;
};

} // namespace WildPalms::PluckerPlugin

#endif // PLUCKERBACKENDPLUGIN_H
