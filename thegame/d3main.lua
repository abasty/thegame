require "objects"
require "meteor"

-- Create the game and globals
game = GameClass:new {
	last_object_t = 0,

	spacecraft = {
		position = { 1, 2, 3 },
	},

	objects = ListClass:new{}
}

D3Camera {
	type = "Maya";
	target = { 0, 0, 0 };
};

-- This callback is called on events
function game:event(evtype, ev, code)
	if code == "K27-up" then
		d3.close()
		return true
	end
	return false
end

-- This callback is called each frame after events and before rendering
function game:step(t)
	-- Create new object every second
	if t - self.last_object_t > 1000 then
		print("Creer un objet")
		self.last_object_t = t
		local m = MeteorClass:new {
			position = { self.spacecraft.position[1] - 100, math.random() * 100 - 50, math.random() * 100 - 50 }
		}
		self.objects:pushright(m)
	end

	-- Move spacecraft
	
	-- Detect collision and remove objects behind spacecraft
end


