/**
 *  @file   LArRecoND/include/LArT0Helper.h
 *
 *  @brief  Header file for using t0 information from hits in ND-LAr
 *
 *  $Log: $
 */
#ifndef LAR_T0_HELPER_H
#define LAR_T0_HELPER_H 1

#include "Objects/CaloHit.h"

#include <algorithm>
#include <cmath>
#include <limits>
#include <vector>

namespace lar_content
{

/**
 *  @brief  LArT0Helper class
 */
class LArT0Helper
{
public:
    /**
     *  @brief  Get the time for input calo hit list, here using median time
     *
     *  @param  inputHitList the list of input CaloHits
     *
     *  @return the median time
     */
    static float GetMedianTime(const pandora::CaloHitList &inputCaloHitList);

    /**
     *  @brief  Return calohits t0 peaks along with their counts (peak t0 <---> hits count)
     *
     *  @param  inputCaloHitList the list of input CaloHits
     *  @param  ticksWindow time window used to group hits into a t0 peak
     *
     *  @return map t0 <---> hits count
     */
    static std::map<float, int> GetT0peaksMap(const pandora::CaloHitList &inputCaloHitList, const float ticksWindow = m_ticksWindow);

private:
    static constexpr float m_ticks2ns = 16.f; ///< ticks to ns conversion
    static constexpr float m_ticksWindow = 16.f; ///< [ns] minimum time difference to consider two t0s as separate

};

//------------------------------------------------------------------------------------------------------------------------------------------

inline float LArT0Helper::GetMedianTime(const pandora::CaloHitList &inputCaloHitList)
{
  std::vector<float> times;

  // Get calo hit times and sort them lowest to highest
  for ( auto const& calohit : inputCaloHitList)
    {
      times.push_back(calohit->GetTime());
    }
  std::sort(times.begin(), times.end());

  if ( size(times) == 0 )
    {
      std::cout << "Empty calo hit list being used in t0 helper." << std::endl;
      return -1.f;
    }
  else if ( size(times) == 1 )
    {
      return times[0];
    }
  // If an even number of hits, average the values on either side of the middle
  else if ( size(times)%2 == 0 )
    {
      float mid_f = float(size(times))/2.0;
      unsigned int mid = (unsigned int)mid_f;
      return (times[mid]+times[mid-1])/2.;
    }
  // If an odd number of hits, grab the middle entry of the vector
  else
    {
      unsigned int mid = (unsigned int)(size(times)/2.0);
      return times[mid];
    }

  return -1.f;
}

//------------------------------------------------------------------------------------------------------------------------------------------
inline std::map<float, int> LArT0Helper::GetT0peaksMap(const pandora::CaloHitList &inputCaloHitList, const float ticksWindow)
{
    std::vector<float> times;
    times.reserve(inputCaloHitList.size());

    for (const pandora::CaloHit *const pCaloHit : inputCaloHitList)
        times.push_back(pCaloHit->GetTime());

    if (times.empty())
    {
        std::cerr << "Empty calo hit list being used in t0 helper." << std::endl;
        return {{-1.f, 0}};
    }

    std::sort(times.begin(), times.end());

    std::map<float, int> t0peaksMap;

    float peakT0 = times.front();   // key of the current peak = its first (lowest) time
    t0peaksMap.emplace(peakT0, 0);

    for (const float t0 : times)
    {
        if (std::fabs(t0 - peakT0) >= ticksWindow)
        {
            peakT0 = t0;            // start a new peak
            t0peaksMap.emplace(peakT0, 0);
        }

        ++t0peaksMap[peakT0];
    }

    return t0peaksMap;
}
//------------------------------------------------------------------------------------------------------------------------------------------

} // namespace lar_content

#endif // #ifndef LAR_T0_HELPER_H
