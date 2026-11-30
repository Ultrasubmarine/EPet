//
//  ColliderComponents.hpp
//  EPet
//
//  Created by marina porkhunova on 30.11.2026.
//

#ifndef ColliderComponents_hpp
#define ColliderComponents_hpp

#include <cstdint>

#include "Point.h"
#include "InputEvents.h"

#include "json.hpp"
#include "registry.hpp"

using json = nlohmann::json;

enum class ColliderSizeSource
{
    RendererObject, /// size of current texture
    Custom
};

class ColliderSystem;

/// AABB. Position from Transform, offset from Pivot
struct Collider
{
    Collider() = default;
    explicit Collider(IPoint size): source(ColliderSizeSource::Custom), size(size) {}
    
private:
    ColliderSizeSource source = ColliderSizeSource::RendererObject;
    IPoint size = IPoint(0, 0); /// in pixels
    
public:
    ColliderSizeSource GetSource() const { return source; }
    IPoint GetSize() const { return size; }
    static void SetSize(entt::registry& registry, entt::entity entity, IPoint size); /// source becomes Custom
    
    static Collider Load(const json& data);
    static void Save(const Collider& obj, json& data);
    
    friend ColliderSystem;
};

/// on entity with Collider that was hit by mouse this frame
struct ColliderHit_OF
{
    enum class Reason : std::uint8_t
    {
        Pressed  = 1 << 0,
        Released = 1 << 1,
        Click    = 1 << 2 /// pressed and released on the same collider
    };
    
    MouseButton button;
    std::uint8_t reasons = 0; /// set of Reason
    
    bool Has(Reason reason) const { return reasons & static_cast<std::uint8_t>(reason); }
    void Add(Reason reason) { reasons |= static_cast<std::uint8_t>(reason); }
};

inline const char* ToString(ColliderHit_OF::Reason reason)
{
    using Reason = ColliderHit_OF::Reason;
    switch(reason)
    {
        case Reason::Pressed:  return "Pressed";
        case Reason::Released: return "Released";
        case Reason::Click:    return "Click";
    }
    return "Unknown";
}

#endif /* ColliderComponents_hpp */
