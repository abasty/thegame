require "objects"

MeteorClass = { }

function MeteorClass:new(object)
	object = create_object_from_class(object, MeteorClass)
	print(object.position[1], object.position[2], object.position[3])
	object.node = D3Model{
		ID = "ninja";
		file = "media/crates/barrel01.3ds";
		position = object.position;
		scale = { 0.2, 0.2, 0.2 };
		rotation = { math.random() * 90, math.random() * 90, math.random() * 90 },
		materials = { { textures = { "media/crates/barrel01.jpg" } } };
		animation_transition_time = 0.15;
	}
	D3Entity(object)
	return object
end