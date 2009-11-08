-- Generic object creation function
function create_object_from_class(object, class)
	object = object or {}
	-- The __index methamethod of the object is stored in its metatable (i.e. class)
	-- As __index directly references a table, accessing an unknown field in object will result
	-- in accessing the same field that table (i.e. in class)
	setmetatable(object, class)
	class.__index = class
	return object
end

-- Generic class creation function
function create_class_from_class(class, parent_class)
	return create_object_from_class(class, parent_class)
end

-- List class

ListClass = {}

function ListClass:new()
	return create_object_from_class({ first = 0, last = -1 }, ListClass)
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
ObjectClass = { }

function ObjectClass:new(o)
	return create_object_from_class(o, ObjectClass)
end

-- The Game class
GameClass = create_class_from_class(nil, ObjectClass)

function GameClass:new(o)
	o = create_object_from_class(o, GameClass)
	d3_game = o
	return o
end

-- The Level class
LevelClass = create_class_from_class(nil, ObjectClass)

function LevelClass:new(o)
	return create_object_from_class(o, LevelClass)
end

function LevelClass:event(ev)
	print "User event must be overriden"
end

-- The d3 object

d3 = { }

function d3.close()
	d3_close()
end

