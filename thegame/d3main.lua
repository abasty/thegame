require "objects"

-- globals
game = {
	last_t = 0
}

-- The first game

-- Initializations
vaisseau = {
	position = { 0, 0, 0 },
}

objets = ListClass:new{}

print (objets)

function game:step(t)
	-- Faire apparaître des objets toutes les secondes 
	if t - self.last_t > 1000 then
		objet = {
--			position = { math.random() * 10 - 5, math.random() * 10 - 5, vaisseau.position
		}
--		objects.push_right()
		print("Creer un objet")
		self.last_t = t
	end

	-- Avancer le vaisseau
	

end
