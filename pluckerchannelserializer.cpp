#include "pluckerchannelserializer.h"

#include <QJsonValue>

namespace WildPalms::PluckerPlugin {

QJsonObject pluckerChannelToJson(const PluckerChannel &c)
{
    QJsonObject o;
    o[QStringLiteral("id")]                      = c.id;
    o[QStringLiteral("name")]                    = c.name;
    o[QStringLiteral("home_url")]                = c.homeUrl;
    o[QStringLiteral("max_depth")]               = c.maxDepth;
    o[QStringLiteral("stay_on_host")]            = c.stayOnHost;
    o[QStringLiteral("depth_first")]             = c.depthFirst;
    o[QStringLiteral("user_agent")]              = c.userAgent;
    o[QStringLiteral("url_pattern")]             = c.urlPattern;
    o[QStringLiteral("bpp")]                     = c.bpp;
    o[QStringLiteral("max_width")]               = c.maxWidth;
    o[QStringLiteral("max_height")]              = c.maxHeight;
    o[QStringLiteral("alt_max_width")]           = c.altMaxWidth;
    o[QStringLiteral("alt_max_height")]          = c.altMaxHeight;
    o[QStringLiteral("no_images")]               = c.noImages;
    o[QStringLiteral("image_compression_limit")] = c.imageCompressionLimit;
    o[QStringLiteral("compression")]             = c.compression;
    o[QStringLiteral("category")]                = c.category;
    o[QStringLiteral("storage_mode")]            = c.storageMode;
    o[QStringLiteral("card_directory")]          = c.cardDirectory;
    o[QStringLiteral("update_enabled")]          = c.updateEnabled;
    o[QStringLiteral("update_frequency")]        = c.updateFrequency;
    o[QStringLiteral("update_period")]           = c.updatePeriod;
    if (c.lastFetched.isValid()) {
        o[QStringLiteral("last_fetched")] = c.lastFetched.toString(Qt::ISODate);
    }
    return o;
}

PluckerChannel pluckerChannelFromJson(const QJsonObject &j)
{
    PluckerChannel c;
    if (j.contains(QStringLiteral("id"))) c.id = j[QStringLiteral("id")].toString();
    c.name                  = j.value(QStringLiteral("name")).toString();
    c.homeUrl               = j.value(QStringLiteral("home_url")).toString();
    c.maxDepth              = j.value(QStringLiteral("max_depth")).toInt(2);
    c.stayOnHost            = j.value(QStringLiteral("stay_on_host")).toBool(false);
    c.depthFirst            = j.value(QStringLiteral("depth_first")).toBool(false);
    c.userAgent             = j.value(QStringLiteral("user_agent")).toString();
    c.urlPattern            = j.value(QStringLiteral("url_pattern")).toString();
    c.bpp                   = j.value(QStringLiteral("bpp")).toInt(8);
    c.maxWidth              = j.value(QStringLiteral("max_width")).toInt(150);
    c.maxHeight             = j.value(QStringLiteral("max_height")).toInt(250);
    c.altMaxWidth           = j.value(QStringLiteral("alt_max_width")).toInt(450);
    c.altMaxHeight          = j.value(QStringLiteral("alt_max_height")).toInt(800);
    c.noImages              = j.value(QStringLiteral("no_images")).toBool(false);
    c.imageCompressionLimit = j.value(QStringLiteral("image_compression_limit")).toInt(50);
    c.compression           = j.value(QStringLiteral("compression"))
                                .toString(QStringLiteral("zlib"));
    c.category              = j.value(QStringLiteral("category")).toString();
    c.storageMode           = j.value(QStringLiteral("storage_mode"))
                                .toString(QStringLiteral("ram"));
    c.cardDirectory         = j.value(QStringLiteral("card_directory")).toString();
    c.updateEnabled         = j.value(QStringLiteral("update_enabled")).toBool(true);
    c.updateFrequency       = j.value(QStringLiteral("update_frequency")).toInt(1);
    c.updatePeriod          = j.value(QStringLiteral("update_period"))
                                .toString(QStringLiteral("days"));
    const QString lf = j.value(QStringLiteral("last_fetched")).toString();
    if (!lf.isEmpty()) {
        c.lastFetched = QDateTime::fromString(lf, Qt::ISODate);
    }
    return c;
}

} // namespace WildPalms::PluckerPlugin
