#ifndef LRUQUEUE_H
#define LRUQUEUE_H

#include <queue>
#include <vector>
#include <unordered_map>


/**
 * Class for a queue for managing the LRU condition.
 */
class LRUQueue
{
public:
    /**
     * Initializing the queue.
     * @param cacheSize The number of cachelines.
     */
    explicit LRUQueue(const int cacheSize)
    {
        for (int i = 0; i < cacheSize; ++i)
        {
            indexToLastAccessMap[i] = -1;
        }

        buildPriorityQueueFromMap();
    }

    /**
     * Updates the clock-tick of the element at the corresponding index. This sets the element at the index as the element most recently used.
     * @param index The index of the element that was accessed.
     * @param clockTick The number of the current clock tick.
     */
    void access(const int index, const int clockTick)
    {
        indexToLastAccessMap[index] = clockTick;
        buildPriorityQueueFromMap();
    }


    /**
     * Gets the index of the LRU element.
     * @return The index to write a new cache line to.
     */
    int getIndexToWriteTo() const
    {
        return priorityQueue.top().second;
    }

private:
    // Maps each index to the clock tick of the last access
    std::unordered_map<int, int> indexToLastAccessMap;

    // For increased performance, we do not iterate over the indexToLastAccessMap.
    // Instead we utilize the priorityQueue to find the number of the LRU cache line.
    std::priority_queue<std::pair<int, int>, std::vector<std::pair<int, int>>, std::greater<>> priorityQueue;

    // After each change of the indexToLastAccessMap the priority queue has to be re-build.
    void buildPriorityQueueFromMap()
    {
        std::priority_queue<std::pair<int, int>, std::vector<std::pair<int, int>>, std::greater<>> newPriorityQueue;

        for (const auto& entry : indexToLastAccessMap)
        {
            // In difference to the map, the first element is the clock tick of the last access as we sort by this value.
            newPriorityQueue.emplace(entry.second, entry.first);
        }

        priorityQueue.swap(newPriorityQueue);
    }
};

#endif
