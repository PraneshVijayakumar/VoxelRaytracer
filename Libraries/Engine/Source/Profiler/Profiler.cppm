export module Engine.Profiler.Profiler;

import std;
import Core.Containers.LinkedList;
import Core.Math.CommonMathUtility;
import Platform.PlatformTime;

namespace forge
{
	export class Profiler
	{
	public:

		static Profiler& getInstance()
		{
			static Profiler profiler;
			return profiler;
		}

		void startup(PlatformTime *platformTime)
		{
			mPlatformTime = platformTime;
		}

		void shutdown()
		{
			this->reset();
		}

		std::size_t getFramerate() const
		{
			return mLastSecondFrametimes.getElementCount();
		}

		void reset()
		{
			mPreviousFrameTimePassed = 0;
			mLastSecondFrametimes.clear();
		}

		void markFrameCompletion()
		{
			if (mPreviousFrameTimePassed == 0) {
				mPreviousFrameTimePassed = mPlatformTime->getTimePassed();
				return;
			}

			const std::uint64_t currentFrameTimePassed = mPlatformTime->getTimePassed();
			const std::uint64_t currentFrametime = currentFrameTimePassed - mPreviousFrameTimePassed;
			mLastSecondFrametimes.append(currentFrametime);

			{ // Remove excess frametimes from the last second frametimes list
				std::uint64_t mLastSecondFrametimesTotal = 0;
				for (const LinkedList<std::uint64_t>::Element *element = mLastSecondFrametimes.getBegin(); element != nullptr; element = mLastSecondFrametimes.getNext(element)) {
					mLastSecondFrametimesTotal += element->mValue;
				}
				while (mLastSecondFrametimesTotal > 1000 && mLastSecondFrametimes.getElementCount() > 1) {
					mLastSecondFrametimesTotal -= mLastSecondFrametimes.getBegin()->mValue;
					mLastSecondFrametimes.remove(mLastSecondFrametimes.getBegin());
				}
			}

			mPreviousFrameTimePassed = currentFrameTimePassed;
		}

	private:

		Profiler() :
		mPlatformTime(nullptr)
		{
			this->reset();
		}

		PlatformTime *mPlatformTime;
		std::uint64_t mPreviousFrameTimePassed;
		LinkedList<std::uint64_t> mLastSecondFrametimes;
	};
}