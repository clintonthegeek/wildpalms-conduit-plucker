#include "pluckerblobbackend.h"

#include <QCryptographicHash>
#include <QDateTime>

#include "palm/sync/ipalmdatabaseaccess.h"
#include "pluckerfetcher.h"

using Kalburator::Sync::BackendRecord;
using Kalburator::Sync::CollectionInfo;

namespace WildPalms::PluckerPlugin {

namespace {
constexpr const char *kCollChannels  = "plucker:channels";
constexpr const char *kCollBootstrap = "plucker:bootstrap";
} // namespace

PluckerBlobBackend::PluckerBlobBackend(
        QList<PluckerChannel>                 channels,
        PluckerFetcher                       *fetcher,
        WildPalms::PalmSync::IPalmDatabaseAccess *device,
        QByteArray                            sysZLibBytes,
        QByteArray                            viewerBytes,
        QObject                              *parent)
    : Kalburator::Sync::IBlobBackend(parent)
    , m_channels(std::move(channels))
    , m_fetcher(fetcher)
    , m_device(device)
    , m_sysZLibBytes(std::move(sysZLibBytes))
    , m_viewerBytes(std::move(viewerBytes))
{
}

PluckerBlobBackend::~PluckerBlobBackend() = default;

QList<CollectionInfo> PluckerBlobBackend::availableCollections()
{
    CollectionInfo channels;
    channels.id   = QString::fromLatin1(kCollChannels);
    channels.name = QStringLiteral("Plucker Channels");
    channels.type = QStringLiteral("plucker");

    CollectionInfo boot;
    boot.id   = QString::fromLatin1(kCollBootstrap);
    boot.name = QStringLiteral("Plucker Bootstrap PRCs");
    boot.type = QStringLiteral("plucker");

    return {channels, boot};
}

CollectionInfo PluckerBlobBackend::collectionInfo(const QString &collectionId)
{
    for (const auto &c : availableCollections()) {
        if (c.id == collectionId) return c;
    }
    return {};
}

QString PluckerBlobBackend::createCollection(const CollectionInfo &)
{
    return {};   // read-only
}

QList<BackendRecord> PluckerBlobBackend::loadRecords(const QString &collectionId)
{
    if (collectionId == QString::fromLatin1(kCollChannels)) {
        return loadChannelRecords();
    }
    if (collectionId == QString::fromLatin1(kCollBootstrap)) {
        return loadBootstrapRecords();
    }
    return {};
}

QList<BackendRecord> PluckerBlobBackend::loadChannelRecords()
{
    QList<BackendRecord> records;
    if (!m_fetcher) return records;

    for (auto &ch : m_channels) {
        if (!pluckerIsDue(ch)) continue;

        const auto result = m_fetcher->fetch(ch);
        if (!result.success) continue;

        BackendRecord r;
        r.id           = QStringLiteral("channel:%1").arg(ch.id);
        r.type         = QStringLiteral("plucker-pdb");
        r.displayName  = ch.name;
        r.data         = result.pdbBytes;
        r.contentHash  = QString::fromLatin1(
            QCryptographicHash::hash(r.data, QCryptographicHash::Sha256).toHex());
        r.lastModified = QDateTime::currentDateTime();
        records.append(r);

        ch.lastFetched = QDateTime::currentDateTime();
    }
    return records;
}

QList<BackendRecord> PluckerBlobBackend::loadBootstrapRecords()
{
    return {};   // implemented in Task 6
}

std::optional<BackendRecord> PluckerBlobBackend::loadRecord(const QString &recordId)
{
    for (const auto &col : availableCollections()) {
        for (const auto &r : loadRecords(col.id)) {
            if (r.id == recordId) return r;
        }
    }
    return std::nullopt;
}

QString PluckerBlobBackend::createRecord(const QString &, const BackendRecord &)
{
    return {};
}

bool PluckerBlobBackend::updateRecord(const BackendRecord &) { return false; }
bool PluckerBlobBackend::deleteRecord(const QString &)        { return false; }

QList<BackendRecord> PluckerBlobBackend::modifiedSince(
    const QString &collectionId, const QDateTime &)
{
    return loadRecords(collectionId);
}

QStringList PluckerBlobBackend::deletedSince(const QString &, const QDateTime &)
{
    return {};
}

} // namespace WildPalms::PluckerPlugin
