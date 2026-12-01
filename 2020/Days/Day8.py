import	collections,\
		\
		CoreLib

class HandheldHalting(CoreLib.BasePuzzle):
	def __init__(self):
		super().__init__()

	def ParseInput(self, input):
		def parseInstruction(instruction):
			if instruction == 'acc':
				return 0
			elif instruction == 'jmp':
				return 1
			else:
				return 2
		self.inputData = [[parseInstruction(ins), int(arg)] for ins, arg in [line.split(' ', 1) for line in CoreLib.InputLineSplit(input)]]

	def RunProgram(self, program):
		accumulator = 0
		numInstructions = len(program)
		instructionIdx = 0
		linesRun = set()
		while instructionIdx < numInstructions:
			if instructionIdx in linesRun:
				break
			linesRun.add(instructionIdx)
			instruction, argument = program[instructionIdx]
			if instruction == 1:
				instructionIdx += argument
			else:
				if instruction == 0:
					accumulator += argument
				instructionIdx += 1
		else:
			return accumulator, numInstructions
		return accumulator, len(linesRun)

	def FindCleanExit(self, program, instructionStart):
		numInstructions = len(self.inputData)
		jmpnopStack = collections.deque()
		sinceLastPop = set()
		accumulator = 0
		prevAccum = 0
		instructionIdx = 0
		prevInstructionIdx = 0
		while instructionIdx < numInstructions:
			if instructionIdx in linesRun:

				break
			linesRun.add(instructionIdx)
			instruction, argument = program[instructionIdx]
			if instruction == 1:
				instructionIdx += argument
			else:
				if instruction == 0:
					accumulator += argument
				instructionIdx += 1
		else:
			return accumulator, numInstructions
		return accumulator, len(linesRun)

	def Run(self, args):
		part = args
		if part == 1:
			return self.RunProgram(self.inputData)[0]
		elif part == 2:
			numInstructions = len(self.inputData)
			maxRun = 0
			for i in range(numInstructions):
				if self.inputData[i][0] == 1:
					self.inputData[i][0] = 2
					accumulator, linesRun = self.RunProgram(self.inputData)
					self.inputData[i][0] = 1
					if linesRun == numInstructions:
						return accumulator
				elif self.inputData[i][0] == 2:
					self.inputData[i][0] = 1
					accumulator, linesRun = self.RunProgram(self.inputData)
					self.inputData[i][0] = 2
					if linesRun == numInstructions:
						return accumulator
			print(maxRun, numInstructions)
			return None

class Day8(CoreLib.BaseDay):
	def __init__(self):
		self.puzzles = [(HandheldHalting, 0, [1, 2])]