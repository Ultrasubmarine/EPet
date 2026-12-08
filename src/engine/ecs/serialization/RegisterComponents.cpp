//
//  RegisterComponents.cpp
//  EPet
//
//  Created by marina porkhunova on 14.09.2025.
//

#include "RegisterComponents.hpp"

#include "CommonComponents.hpp"
#include "ColliderComponents.hpp"
#include "TimeComponents.hpp"
#include "SaveComponents.hpp"
#include "LoadComponents.hpp"

void RegisterComponents()
{
    GenerateLoadingFunction<Sorting>("Sorting", &Sorting::Load);
    GenerateSaveFunction<Sorting>("Sorting", &Sorting::Save);

    GenerateLoadingFunction<Transform>("Transform", &Transform::Load);
    GenerateSaveFunction<Transform>("Transform", &Transform::Save);

    GenerateLoadingFunction<Pivot>("Pivot", &Pivot::Load);
    GenerateSaveFunction<Pivot>("Pivot", &Pivot::Save);

    GenerateLoadingFunction<Image>("Image", &Image::Load);
    GenerateSaveFunction<Image>("Image", &Image::Save);
    
    GenerateLoadingFunction<Animator>("Animator", &Animator::Load);
    GenerateSaveFunction<Animator>("Animator", &Animator::Save);
    
    GenerateLoadingFunction<Text>("TextImage", &Text::Load);
    GenerateSaveFunction<Text>("TextImage", &Text::Save);
    
    GenerateLoadingFunction<RendererObject>("RendererObject", &RendererObject::Load);
    GenerateSaveFunction<RendererObject>("RendererObject", &RendererObject::Save);
    
    GenerateLoadingFunction<Collider>("Collider", &Collider::Load);
    GenerateSaveFunction<Collider>("Collider", &Collider::Save);
    
    GenerateLoadingFunction<Lifetime>("Lifetime", &Lifetime::Load);
}
