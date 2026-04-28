#include "pluckerconfig.h"
#include <QSettings>
#include <QDir>

void PluckerConfig::addChannel(const PluckerChannel &channel)
{
    m_channels.append(channel);
}

void PluckerConfig::updateChannel(const PluckerChannel &channel)
{
    for (int i = 0; i < m_channels.size(); ++i) {
        if (m_channels[i].id == channel.id) {
            m_channels[i] = channel;
            return;
        }
    }
}

void PluckerConfig::removeChannel(const QString &id)
{
    m_channels.removeIf([&id](const PluckerChannel &ch) {
        return ch.id == id;
    });
}

PluckerConfig::PluckerChannel PluckerConfig::channel(const QString &id) const
{
    for (const auto &ch : m_channels) {
        if (ch.id == id) return ch;
    }
    return PluckerChannel();
}

QList<PluckerConfig::PluckerChannel> PluckerConfig::channels() const
{
    return m_channels;
}

void PluckerConfig::load(const QString &syncPath)
{
    m_channels.clear();
    QString configFile = QDir(syncPath).filePath(QStringLiteral(".wildpalms.conf"));
    QSettings settings(configFile, QSettings::IniFormat);

    settings.beginGroup(QStringLiteral("Plucker"));
    QStringList ids = settings.value(QStringLiteral("channelIds")).toStringList();
    settings.endGroup();

    for (const QString &id : ids) {
        settings.beginGroup(QStringLiteral("Plucker-%1").arg(id));

        PluckerChannel ch;
        ch.id = id;
        ch.name = settings.value("name").toString();
        ch.homeUrl = settings.value("homeUrl").toString();
        ch.maxDepth = settings.value("maxDepth", 2).toInt();
        ch.stayOnHost = settings.value("stayOnHost", false).toBool();
        ch.depthFirst = settings.value("depthFirst", false).toBool();
        ch.userAgent = settings.value("userAgent").toString();
        ch.urlPattern = settings.value("urlPattern").toString();
        ch.bpp = settings.value("bpp", 8).toInt();
        ch.maxWidth = settings.value("maxWidth", 150).toInt();
        ch.maxHeight = settings.value("maxHeight", 250).toInt();
        ch.altMaxWidth = settings.value("altMaxWidth", 450).toInt();
        ch.altMaxHeight = settings.value("altMaxHeight", 800).toInt();
        ch.noImages = settings.value("noImages", false).toBool();
        ch.imageCompressionLimit = settings.value("imageCompressionLimit", 50).toInt();
        ch.compression = settings.value("compression", "zlib").toString();
        ch.category = settings.value("category").toString();
        ch.storageMode = settings.value("storageMode", "ram").toString();
        ch.cardDirectory = settings.value("cardDirectory").toString();
        ch.updateEnabled = settings.value("updateEnabled", true).toBool();
        ch.updateFrequency = settings.value("updateFrequency", 1).toInt();
        ch.updatePeriod = settings.value("updatePeriod", "days").toString();
        ch.lastFetched = settings.value("lastFetched").toDateTime();

        settings.endGroup();
        m_channels.append(ch);
    }
}

void PluckerConfig::save(const QString &syncPath)
{
    QString configFile = QDir(syncPath).filePath(QStringLiteral(".wildpalms.conf"));
    QSettings settings(configFile, QSettings::IniFormat);

    QStringList ids;
    for (const auto &ch : m_channels) {
        ids.append(ch.id);
    }
    settings.beginGroup(QStringLiteral("Plucker"));
    settings.setValue(QStringLiteral("channelIds"), ids);
    settings.endGroup();

    for (const auto &ch : m_channels) {
        settings.beginGroup(QStringLiteral("Plucker-%1").arg(ch.id));
        settings.setValue("name", ch.name);
        settings.setValue("homeUrl", ch.homeUrl);
        settings.setValue("maxDepth", ch.maxDepth);
        settings.setValue("stayOnHost", ch.stayOnHost);
        settings.setValue("depthFirst", ch.depthFirst);
        settings.setValue("userAgent", ch.userAgent);
        settings.setValue("urlPattern", ch.urlPattern);
        settings.setValue("bpp", ch.bpp);
        settings.setValue("maxWidth", ch.maxWidth);
        settings.setValue("maxHeight", ch.maxHeight);
        settings.setValue("altMaxWidth", ch.altMaxWidth);
        settings.setValue("altMaxHeight", ch.altMaxHeight);
        settings.setValue("noImages", ch.noImages);
        settings.setValue("imageCompressionLimit", ch.imageCompressionLimit);
        settings.setValue("compression", ch.compression);
        settings.setValue("category", ch.category);
        settings.setValue("storageMode", ch.storageMode);
        settings.setValue("cardDirectory", ch.cardDirectory);
        settings.setValue("updateEnabled", ch.updateEnabled);
        settings.setValue("updateFrequency", ch.updateFrequency);
        settings.setValue("updatePeriod", ch.updatePeriod);
        settings.setValue("lastFetched", ch.lastFetched);
        settings.endGroup();
    }

    settings.sync();
}
