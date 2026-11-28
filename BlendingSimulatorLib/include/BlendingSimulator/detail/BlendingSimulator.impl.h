#include <fstream>

#include "BlendingSimulator/Particle.h"

template<typename Parameters>
blendingsimulator::BlendingSimulator<Parameters>::BlendingSimulator(SimulationParameters simulationParameters)
	: simulationParameters(simulationParameters)
	, paused(false)
	, randomEngine(simulationParameters.seed ? *simulationParameters.seed : std::random_device{}())
	, heapSizeX(0)
	, heapSizeZ(0)
	, heapMap(nullptr)
{
}

// Defined inside the namespace: ISO C++ looks up the name after ::~ in the scope of the name before it
namespace blendingsimulator {
template<typename Parameters>
BlendingSimulator<Parameters>::~BlendingSimulator()
{
	if (heapMap) {
		delete[] heapMap;
		heapMap = nullptr;
	}
}
} // namespace blendingsimulator

template<typename Parameters>
float* blendingsimulator::BlendingSimulator<Parameters>::getHeapMap()
{
	updateHeapMap();

	return this->heapMap;
}

template<typename Parameters>
std::pair<float, float> blendingsimulator::BlendingSimulator<Parameters>::getHeapWorldSize()
{
	return {simulationParameters.heapWorldSizeX, simulationParameters.heapWorldSizeZ};
}

template<typename Parameters>
std::pair<unsigned int, unsigned int> blendingsimulator::BlendingSimulator<Parameters>::getHeapMapSize()
{
	return {heapSizeX, heapSizeZ};
}

template<typename Parameters>
void blendingsimulator::BlendingSimulator<Parameters>::pause()
{
	paused = true;
}

template<typename Parameters>
void blendingsimulator::BlendingSimulator<Parameters>::resume()
{
	paused = false;
}

template<typename Parameters>
bool blendingsimulator::BlendingSimulator<Parameters>::isPaused()
{
	return paused.load();
}

template<typename Parameters>
void blendingsimulator::BlendingSimulator<Parameters>::stack(float x, float z, const Parameters& parameters)
{
	float volumePerParticle = 1.0f / simulationParameters.particlesPerCubicMeter;
	parameterBuffer.push(parameters);
	lastX = x;
	lastZ = z;

	if (!parameterBuffer.contains(volumePerParticle)) {
		return;
	}

	// Taking volume out of the buffer does not change its composition, so all particles of this call are alike
	const Parameters particle = parameterBuffer.pop(volumePerParticle);
	this->stackSingle(x, z, particle);
	while (parameterBuffer.contains(volumePerParticle)) {
		parameterBuffer.remove(volumePerParticle);
		this->stackSingle(x, z, particle);
	}
}

template<typename Parameters>
void blendingsimulator::BlendingSimulator<Parameters>::stackRest()
{
	if (parameterBuffer.getVolume() > 1e-12) {
		const Parameters rest = parameterBuffer;
		parameterBuffer.clear();
		this->stackSingle(lastX, lastZ, rest);
	}
}

template<typename Parameters>
void blendingsimulator::BlendingSimulator<Parameters>::initializeHeapMap(unsigned int pHeapSizeX, unsigned int pHeapSizeZ)
{
	if (heapMap) {
		throw std::runtime_error("invalid call to BlendingSimulatorCli::initializeHeapMap(): heap map already initialized");
	}

	heapSizeX = pHeapSizeX;
	heapSizeZ = pHeapSizeZ;

	heapMap = new float[pHeapSizeZ * pHeapSizeX];
	for (unsigned int z = 0; z < pHeapSizeZ; z++) {
		for (unsigned int x = 0; x < pHeapSizeX; x++) {
			heapMap[z * pHeapSizeX + x] = 0.0f;
		}
	}
}
