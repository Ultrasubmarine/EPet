//
//  CommonComponents.hpp
//  EPet
//
//  Created by marina porkhunova on 27.01.2025.
//

#ifndef CommonComponents_hpp
#define CommonComponents_hpp

#include <stdio.h>
#include <iostream>

#include "Point.h"

#include "json.hpp"
#include "registry.hpp"

using json = nlohmann::json;
struct Texture;


struct Sorting
{
    Sorting() = default;
    explicit Sorting(int layer): layer(layer) {}
    
private:
    int layer = 0;
    
public:
    int GetLayer() const { return layer;}
    static void SetLayer(entt::registry& registry, entt::entity entity, int value);
    
    static Sorting Load(const json& data);
    static void Save(const Sorting& obj, json& data);
};

// for _registry.ctx. It's not usual component
struct SortingState {
    bool dirty = false;
};

struct Transform
{
    IPoint position = IPoint(0, 0);
    
    static Transform Load(const json& data);
    static void Save(const Transform& obj, json& data);
};

/// point - in parts of texture size: (0,0) - top left, (1,1) - bottom right
struct Pivot
{
    static constexpr Point<float> TopLeft{0.f, 0.f};
    static constexpr Point<float> TopCenter{0.5f, 0.f};
    static constexpr Point<float> TopRight{1.f, 0.f};
    static constexpr Point<float> CenterLeft{0.f, 0.5f};
    static constexpr Point<float> Center{0.5f, 0.5f};
    static constexpr Point<float> CenterRight{1.f, 0.5f};
    static constexpr Point<float> BottomLeft{0.f, 1.f};
    static constexpr Point<float> BottomCenter{0.5f, 1.f};
    static constexpr Point<float> BottomRight{1.f, 1.f};
    
    Point<float> point = TopLeft;
    
    static Pivot Load(const json& data);
    static void Save(const Pivot& obj, json& data);
};

struct Image
{
    Image() = default;
    explicit Image(const std::string& resoursesId): resoursesId(resoursesId) {}
    
private:
    std::string resoursesId;
 
public:
    const std::string& GetImageId() const { return resoursesId;}
    static void SetImage(entt::registry& registry, entt::entity entity, std::string resourceId);
    
    static Image Load(const json& data);
    static void Save(const Image& obj, json& data);
};

struct UpdateImage
{
};

struct Animation;

struct Animator
{
    std::string resoursesId;
    std::shared_ptr<const Animation> animation;
    
    double timer = 0;
    int frame = 0;
    
    static Animator Load(const json& data);
    static void Save(const Animator& obj, json& data);
};

struct AnimationFinished
{
    std::string resoursesId;
};

struct AnimationFinished_OF /// one shot
{
    std::string resoursesId;
};

struct SwitchAnimation /// request, runtime only
{
    std::shared_ptr<const Animation> animation;
};

struct AnimationSwitched_OF /// one shot
{
    std::string resoursesId; /// new animation
};

struct RendererObject
{
private:
    std::shared_ptr<Texture> resource;
    
public:
    const std::shared_ptr<Texture>& GetTexture() const { return resource; }
    static void SetTexture(entt::registry& registry, entt::entity entity, std::shared_ptr<Texture> texture);
    
    static RendererObject Load(const json& data);
    static void Save(const RendererObject& obj, json& data);
};

#include "IFontLoader.hpp"
class TextUpdateSystem;

struct Text
{
private:
    std::string text;
    std::shared_ptr<Font> font;
    FontSettings settings;
    
public:
    static Text Load(const json& data);
    static void Save(const Text& obj, json& data);
    
    friend TextUpdateSystem;
};

struct SetNewText
{
    std::string text;
};

struct SetNewFont
{
    std::string fontName;
};

struct SetNewFontSettings
{
    FontSettings settings;
};

struct NeedUpdateText // if smth changed in settings/text/font
{
};

#endif /* CommonComponents_hpp */
