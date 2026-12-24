#include "PEFileSystem.h"
#include "PEApp.h"

namespace PE {

    ArchiveManager::ArchiveManager()
    {
    }

    ArchiveManager::~ArchiveManager()
    {
        for (auto& a : m_Archives)
        {
            a.second->unload();
            ArchiveFactoryMap::iterator fit = m_ArchiveFactories.find(a.second->getType());
            PE_SAFE_DELETE(a.second);
        }

        m_Archives.clear();
    }

    Archive* ArchiveManager::getArchive(const std::string& filename)
    {
        ArchiveMapItr i = m_Archives.find(filename);
        if (i != m_Archives.end())
            return i->second;
    
        return nullptr;
    }

    Archive* ArchiveManager::load(const std::string& name, const std::string& type, bool readOnly)
    {
        ArchiveMapItr i = m_Archives.find(name);
        Archive* pArch = nullptr;

        if (i == m_Archives.end())
        {
            ArchiveFactoryMap::iterator it = m_ArchiveFactories.find(type);
            if (it == m_ArchiveFactories.end())
            {
                LOG(LogError, "[ArchiveManager] Could not find ArchiveFactory for type \'" + type + "\'");
                return nullptr;
            }

            pArch = it->second->createInstance(name, readOnly);
            if (!pArch)
            {
                LOG(LogError, "[ArchiveManager] Could not create Archive instance for \'" + name + "\' of type \'" + type + "\'");
                return nullptr;
            }

            pArch->load();
            m_Archives[name] = pArch;
        }
        else
        {
            pArch = i->second;
        }

        return pArch;
    }

    void ArchiveManager::unload(Archive* archive)
    {
        unload(archive->getName());
    }

    void ArchiveManager::unload(const std::string& filename)
    {
        ArchiveMapItr i = m_Archives.find(filename);

        if (i != m_Archives.end())
        {
            i->second->unload();
            ArchiveFactoryMap::iterator fit = m_ArchiveFactories.find(i->second->getType());
            if (fit == m_ArchiveFactories.end())
            {
                LOG(LogError, "[ArchiveManager] Could not find ArchiveFactory!!");
                return;
            }

            PE_SAFE_DELETE(fit->second);
            m_Archives.erase(i);
        }
    }

    ArchiveMapItr ArchiveManager::getArchiveIterator()
    {
        return m_Archives.begin();
    }

    void ArchiveManager::addArchiveFactory(ArchiveFactory* factory)
    {
        m_ArchiveFactories.emplace(factory->getType(), factory);
        LOG(LogInfo, "[ArchiveManager] ArchiveFactory registered for type " + factory->getType() + ".");
    }   
}