#include "pluckerchannel.h"

#include <QRegularExpression>

namespace WildPalms::PluckerPlugin {

bool pluckerIsDue(const PluckerChannel &channel)
{
    if (!channel.updateEnabled) return false;
    if (!channel.lastFetched.isValid()) return true;
    return QDateTime::currentDateTime() >= pluckerNextDueTime(channel);
}

QDateTime pluckerNextDueTime(const PluckerChannel &channel)
{
    if (!channel.lastFetched.isValid()) return QDateTime();

    QDateTime next = channel.lastFetched;
    int freq = qMax(1, channel.updateFrequency);

    if (channel.updatePeriod == "hours")        next = next.addSecs(freq * 3600);
    else if (channel.updatePeriod == "days")    next = next.addDays(freq);
    else if (channel.updatePeriod == "weeks")   next = next.addDays(freq * 7);
    else if (channel.updatePeriod == "months")  next = next.addMonths(freq);
    else                                        next = next.addDays(freq);

    return next;
}

QString pluckerSanitizeDocFile(const QString &name)
{
    QString safe = name;
    safe.replace(QRegularExpression(QStringLiteral("[^a-zA-Z0-9_-]")),
                 QStringLiteral("_"));
    if (safe.isEmpty()) safe = QStringLiteral("untitled");
    return safe;
}

QStringList pluckerBuildCliArgs(const PluckerChannel &channel,
                                  const QString &outputDir)
{
    QStringList args;
    args << QStringLiteral("--home-url=%1").arg(channel.homeUrl);
    args << QStringLiteral("--doc-name=%1").arg(channel.name);
    args << QStringLiteral("--doc-file=%1").arg(pluckerSanitizeDocFile(channel.name));
    args << QStringLiteral("--pluckerdir=%1").arg(outputDir);
    args << QStringLiteral("--maxdepth=%1").arg(channel.maxDepth);
    args << QStringLiteral("--bpp=%1").arg(channel.bpp);
    args << QStringLiteral("--maxwidth=%1").arg(channel.maxWidth);
    args << QStringLiteral("--maxheight=%1").arg(channel.maxHeight);
    args << QStringLiteral("--alt-maxwidth=%1").arg(channel.altMaxWidth);
    args << QStringLiteral("--alt-maxheight=%1").arg(channel.altMaxHeight);
    args << QStringLiteral("--compression=%1").arg(channel.compression);

    if (channel.stayOnHost) args << QStringLiteral("--stayonhost");
    if (channel.depthFirst) args << QStringLiteral("--depth-first");
    if (channel.noImages)   args << QStringLiteral("--noimages");
    if (!channel.category.isEmpty())  args << QStringLiteral("--category=%1").arg(channel.category);
    if (!channel.userAgent.isEmpty()) args << QStringLiteral("--user-agent=%1").arg(channel.userAgent);
    if (!channel.urlPattern.isEmpty())args << QStringLiteral("--staybelow=%1").arg(channel.urlPattern);
    args << QStringLiteral("--no-urlinfo");
    return args;
}

} // namespace WildPalms::PluckerPlugin
