import Core.MemoryManagement.StackMemoryManager;
import Core.MemoryManagement.GeneralMemoryManager;
import Engine.Engine;

namespace forge
{
    int forgeMain()
    {
        StackMemoryManager::getInstance().startup(100000000);

        Engine *engine = new Engine;
        engine->run();
        GeneralMemoryManager::getInstance().destroyObject(engine);

        StackMemoryManager::getInstance().shutdown();
        return 0;
    }
}

int main()
{
    return forge::forgeMain();
}