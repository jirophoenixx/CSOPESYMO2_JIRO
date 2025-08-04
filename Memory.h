#pragma once
#include <string>
#include <vector>
#include <unordered_map>

class IMemoryAllocator {
public:
	virtual bool allocate(size_t size, int id) = 0;
	virtual void deallocate(int id) = 0;

	virtual size_t getMaximumSize() = 0;
	virtual size_t getAllocatedSize() = 0;

	virtual size_t getMaxFrames() = 0;
	virtual size_t getFrameIn() = 0;

};

class DemandPagingAllocator : public IMemoryAllocator {
private:
	size_t maximumSize;
	size_t frameSize;
	size_t num_frames;

	std::vector<int> allocationMap;
	std::queue<int> freeFrameList;

	void initializeMemory() {
		for (size_t i = 0; i < num_frames; i++) {
			allocationMap.push_back(-1);
			freeFrameList.push(i);
		}
	}

	bool canAllocateAt(size_t numFramesNeeded) {
		
		return (freeFrameList.size() >= numFramesNeeded);
	}

	void allocateAt(size_t numFramesNeeded, int id) {
		for (size_t i = 0; i < numFramesNeeded; i++) {
			int index = freeFrameList.front();
			freeFrameList.pop();
			allocationMap[index] = id;
		}
	}

public:
	size_t getMaximumSize() override { return maximumSize; }
	size_t getAllocatedSize() override { return frameSize * (num_frames-freeFrameList.size()); }

	size_t getMaxFrames() override { return num_frames; }
	size_t getFrameIn() override { return (num_frames - freeFrameList.size()); }

	DemandPagingAllocator(size_t maximumSize, size_t frameSize) : maximumSize(maximumSize), 
		frameSize(frameSize), num_frames(maximumSize/ frameSize){
		initializeMemory();
	}

	~DemandPagingAllocator() {
		allocationMap.clear();
	}

	bool allocate(size_t size, int id) override {
		int frames_needed = 1 + ((size - 1) / frameSize);

		if (canAllocateAt(frames_needed)) {
			allocateAt(frames_needed, id);
			return true;
		}

		return false;
	}

	void deallocate(int id) override {
		for (size_t i = 0; i < num_frames; i++) {
			if (allocationMap[i] == id) {
				allocationMap[i] = -1;
				freeFrameList.push(i); 
			}
		}
	}
};
