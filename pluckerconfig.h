#ifndef PLUCKERCONFIG_H
#define PLUCKERCONFIG_H

#include "pluckerchannel.h"

#include <QList>
#include <QString>

class PluckerConfig
{
public:
    PluckerConfig() = default;

    using PluckerChannel = WildPalms::PluckerPlugin::PluckerChannel;

    void addChannel(const PluckerChannel &channel);
    void updateChannel(const PluckerChannel &channel);
    void removeChannel(const QString &id);
    PluckerChannel channel(const QString &id) const;
    QList<PluckerChannel> channels() const;

    void load(const QString &syncPath);
    void save(const QString &syncPath);

    // Compatibility shims so legacy callers keep compiling.
    static bool        isDue(const PluckerChannel &c)          { return WildPalms::PluckerPlugin::pluckerIsDue(c); }
    static QDateTime   nextDueTime(const PluckerChannel &c)    { return WildPalms::PluckerPlugin::pluckerNextDueTime(c); }
    static QString     sanitizeDocFile(const QString &name)    { return WildPalms::PluckerPlugin::pluckerSanitizeDocFile(name); }
    static QStringList buildCLIArgs(const PluckerChannel &c,
                                    const QString &outputDir)  { return WildPalms::PluckerPlugin::pluckerBuildCliArgs(c, outputDir); }

private:
    QList<PluckerChannel> m_channels;
};

#endif // PLUCKERCONFIG_H
