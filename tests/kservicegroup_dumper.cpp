/*
    SPDX-FileCopyrightText: 2002-2006 David Faure <faure@kde.org>

    SPDX-License-Identifier: LGPL-2.0-only
*/

#include <QCoreApplication>
#include <Sonic/Logging/Log>
#include <kservice.h>
#include <kservicegroup.h>

int main(int argc, char *argv[])
{
    QCoreApplication k(argc, argv);

    KServiceGroup::Ptr root = KServiceGroup::root();
    KServiceGroup::List list = root->entries();

    KServiceGroup::Ptr first;

    sonicInfo().noquote() << "Found" << list.count() << "entries";
    for (const KSycocaEntry::Ptr &p : std::as_const(list)) {
        if (p->isType(KST_KService)) {
            KService::Ptr service(static_cast<KService *>(p.data()));
            sonicInfo().noquote() << service->name();
            sonicInfo().noquote() << service->entryPath();
        } else if (p->isType(KST_KServiceGroup)) {
            KServiceGroup::Ptr serviceGroup(static_cast<KServiceGroup *>(p.data()));
            sonicInfo().noquote() << "            " << serviceGroup->caption() << "-->";
            if (!first) {
                first = serviceGroup;
            }
        } else {
            sonicInfo() << "KServiceGroup: Unexpected object in list!";
        }
    }

    if (first) {
        list = first->entries();
        sonicInfo().noquote() << "Found" << list.count() << "entries";
        for (const KSycocaEntry::Ptr &p : std::as_const(list)) {
            if (p->isType(KST_KService)) {
                KService::Ptr service(static_cast<KService *>(p.data()));
                sonicInfo().noquote() << "            " << service->name();
            } else if (p->isType(KST_KServiceGroup)) {
                KServiceGroup::Ptr serviceGroup(static_cast<KServiceGroup *>(p.data()));
                sonicInfo().noquote() << "            " << serviceGroup->caption() << "-->";
            } else {
                sonicInfo() << "KServiceGroup: Unexpected object in list!";
            }
        }
    }

    return 0;
}
