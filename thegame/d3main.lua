D3Game {
	-- This callback is called on events
	event = function (self, evtype, ev, code)
		if code == "K27-up" then
			d3.close()
			return true
		end
		return false
	end
}