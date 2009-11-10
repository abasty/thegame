require "objects"
require "meteor"

-- Create the game and globals
game = GameClass:new {
	last_object_t = 0,
	last_spacecraft_t = 0,

	spacecraft = {
		position = { 0, 0, 0 };
		speed = { 0, 0, -100 };
		dt = 10;
		node = D3Camera {
			type = "FPS";
			position = { 0, 0, 0 };
			target = { 0, 0, -10000000 };
		};
	},

	objects = ListClass:new{},
	
	background = D3Background {
		color = 0xFF0000;
		skybox = "media/skybox/sky";
	};
}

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
	if t - self.last_object_t > 200 then
		self.last_object_t = t
		local m = MeteorClass:new {
			position = { math.random() * 300 - 150, math.random() * 300 - 150, self.spacecraft.position[3] - 1000 }
		}
		self.objects:pushright(m)
		local first_object = self.objects[self.objects.first]
		if first_object.position[3] > self.spacecraft.position[3] + 1000 then
--			print(first_object.position[3], self.spacecraft.position[3])
			self.objects:popleft(m)
			d3_node_remove(first_object.node)
		end
	end

	-- Move spacecraft
	if t - self.last_spacecraft_t > self.spacecraft.dt then
		self.last_spacecraft_t = t
		self.spacecraft.position[1] = self.spacecraft.position[1] + self.spacecraft.speed[1] * self.spacecraft.dt / 1000
		self.spacecraft.position[2] = self.spacecraft.position[2] + self.spacecraft.speed[2] * self.spacecraft.dt / 1000
		self.spacecraft.position[3] = self.spacecraft.position[3] + self.spacecraft.speed[3] * self.spacecraft.dt / 1000
		d3_node_set(self.spacecraft.node, { position = self.spacecraft.position })
	end	
	
	-- Detect collision and remove objects behind spacecraft
end


