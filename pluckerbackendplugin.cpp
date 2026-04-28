#include "pluckerbackendplugin.h"

#include <QCoreApplication>
#include <QDir>
#include <QFile>
#include <QFileInfo>
#include <QJsonArray>
#include <QJsonObject>

#include <KPluginFactory>

#include "palm/palmdeviceconnection.h"
#include "pluckerblobbackend.h"
#include "pluckerchannelserializer.h"
#include "pluckerfetcher.h"
#include "pluckersettingswidget.h"

namespace WildPalms::PluckerPlugin {

PluckerBackendPlugin::PluckerBackendPlugin(QObject *parent)
    : QObject(parent)
{
}

PluckerBackendPlugin::~PluckerBackendPlugin() = default;

QIcon PluckerBackendPlugin::icon() const
{
    return QIcon::fromTheme(QStringLiteral("text-html"));
}

QWidget *PluckerBackendPlugin::createSettingsWidget(QWidget *parent)
{
    return new PluckerSettingsWidget(this, parent);
}

void PluckerBackendPlugin::loadSettings(const QJsonObject &settings)
{
    m_channels.clear();
    const QJsonArray arr = settings.value(QStringLiteral("channels")).toArray();
    for (const auto &v : arr) {
        m_channels.append(pluckerChannelFromJson(v.toObject()));
    }
}

QJsonObject PluckerBackendPlugin::saveSettings() const
{
    QJsonArray arr;
    for (const auto &c : m_channels) arr.append(pluckerChannelToJson(c));
    QJsonObject o;
    o[QStringLiteral("channels")] = arr;
    return o;
}

void PluckerBackendPlugin::setChannels(QList<PluckerChannel> channels)
{
    m_channels = std::move(channels);
}

WildPalms::IBackendPlugin::ProvidedBackends
PluckerBackendPlugin::createBackends(Kalburator::Sync::ISyncHost * /*host*/,
                                       PalmDeviceConnection         *device)
{
    if (!m_fetcher) m_fetcher = new PluckerFetcher(this);

    WildPalms::PalmSync::IPalmDatabaseAccess *db =
        device ? device->device() : nullptr;

    m_backend = new PluckerBlobBackend(
        m_channels,
        m_fetcher,
        db,
        loadViewerPrc(QStringLiteral("SysZLib.prc")),
        loadViewerPrc(QStringLiteral("viewer_en.prc")));

    return { m_backend, nullptr };
}

QByteArray PluckerBackendPlugin::loadViewerPrc(const QString &filename) const
{
    auto tryRead = [](const QString &path) -> QByteArray {
        QFile f(path);
        if (!f.open(QIODevice::ReadOnly)) return {};
        return f.readAll();
    };

#ifdef PLUCKER_DATA_DIR
    const QString dev = QStringLiteral(PLUCKER_DATA_DIR "/viewer/") + filename;
    if (auto bytes = tryRead(dev); !bytes.isEmpty()) return bytes;
#endif
    const QString installed = QCoreApplication::applicationDirPath()
        + QStringLiteral("/../share/wildpalms/plucker/viewer/") + filename;
    return tryRead(installed);
}

} // namespace WildPalms::PluckerPlugin

K_PLUGIN_FACTORY_WITH_JSON(
    PluckerBackendPluginFactory,
    "plucker-backend-plugin.json",
    registerPlugin<WildPalms::PluckerPlugin::PluckerBackendPlugin>();)

#include "pluckerbackendplugin.moc"
