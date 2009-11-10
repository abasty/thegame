require "objects"

MeteorClass = { }

function MeteorClass:new(object)
	local images = { "barrel01", "digrevb1", "jonb1", "jonb2", "Ozb1", "pavorb1", "santuralb1", "Wilkob1" }
	object = create_object_from_class(object, MeteorClass)
	object.node = D3Model{
		ID = "ninja";
		file = "media/crates/barrel01.3ds";
		position = object.position;
		scale = { 0.2, 0.2, 0.2 };
		rotation = { math.random() * 90, math.random() * 90, math.random() * 90 },
		materials = { { textures = { "media/crates/"..images[math.random(#images)]..".jpg" } } };
		animation_transition_time = 0.15;
	}
	D3Entity(object)
	return object
end