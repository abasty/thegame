-- List class

ListClass = {}

function ListClass:new()
	o = { first = 0, last = -1 }
	setmetatable(o, self)
	self.__index = self
	return o
end

function ListClass:pushleft(value)
	local first = self.first - 1
	self.first = first
	self[first] = value
end

function ListClass:pushright(value)
	local last = self.last + 1
	self.last = last
	self[last] = value
end

function ListClass:popleft()
	local first = self.first
	if first > self.last then error("List is empty") end
	local value = self[first]
	self[first] = nil        -- to allow garbage collection
	self.first = first + 1
	return value
end

function ListClass:popright()
	local last = self.last
	if self.first > last then error("List is empty") end
	local value = self[last]
	self[last] = nil         -- to allow garbage collection
	self.last = last - 1
	return value
end

-- The Object class
Object = { }

function Object:new(o)
	o = o or {}
	setmetatable(o, self)
	self.__index = self
	return o
end

-- The Level class
Level = Object:new()

function Level:new(o)
	-- This will create an object with Level as metatable
	o = Object.new(Level, o)
	-- The object is the current level (ie register it for user events)
	return o
end

function Level:event(ev)
	print "User event must be overriden"
end

-- The Entity class
Entity = Object:new {
	position = { 0, 0, 0 },
	bag = {}
}
