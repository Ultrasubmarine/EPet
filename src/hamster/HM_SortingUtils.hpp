//
//  HM_SortingUtils.hpp
//  EPet
//
//  Created by marina porkhunova on 08.12.2026.
//

#ifndef HM_SortingUtils_hpp
#define HM_SortingUtils_hpp

// TODO: maybe move to engine: SortingSystem sorts by y inside one layer
/// y - bottom of object on screen. Lower on screen -> higher layer
inline int LayerByY(int baseLayer, int y)
{
    return baseLayer + y;
}

#endif /* HM_SortingUtils_hpp */
