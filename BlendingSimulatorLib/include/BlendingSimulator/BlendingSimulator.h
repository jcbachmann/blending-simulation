#ifndef BlendingSimulator_H
#define BlendingSimulator_H

#include <deque>
#include <vector>
#include <mutex>
#include <map>
#include <atomic>
#include <random>

#include "RandomEngine.h"
#include "SimulationParameters.h"

namespace blendingsimulator
{
template<typename Parameters>
struct Particle;

template<typename Parameters>
class BlendingSimulator
{
	public:
		std::deque<Particle<Parameters>*> activeOutputParticles;
		std::deque<Particle<Parameters>*> inactiveOutputParticles;
		std::mutex outputParticlesMutex;

		explicit BlendingSimulator(SimulationParameters simulationParameters);
		virtual ~BlendingSimulator();

		float* getHeapMap();
		std::pair<float, float> getHeapWorldSize();
		std::pair<unsigned int, unsigned int> getHeapMapSize();

		virtual void pause();
		virtual void resume();
		virtual bool isPaused();

		virtual void stack(float x, float z, const Parameters& parameters);

		virtual void clear() = 0;
		virtual void finishStacking() = 0;
		virtual bool reclaimingFinished() = 0;
		virtual Parameters reclaim(float position) = 0;

	protected:
		static constexpr const float pi = 3.141592653589793238463f;

		SimulationParameters simulationParameters;

		std::atomic<bool> paused;

		// Random number generator of this simulator instance, seeded from simulationParameters.seed if set
		RandomEngine randomEngine;

		unsigned int heapSizeX;
		unsigned int heapSizeZ;
		float* heapMap;

		void initializeHeapMap(unsigned int pHeapSizeX, unsigned int pHeapSizeZ);

		virtual void stackSingle(float x, float z, const Parameters& parameters) = 0;

		// Stacks what stack() keeps in its buffer, less than one particle, as a last, smaller particle at the last stack position, so that
		// no material is lost; the particle simulators call it in finishStacking
		void stackRest();

		virtual void updateHeapMap()
		{
		};

	private:
		Parameters parameterBuffer;
		float lastX = 0.0f;
		float lastZ = 0.0f;
};
}

#include "detail/BlendingSimulator.impl.h"

#endif
