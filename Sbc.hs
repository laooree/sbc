import System.Environment (getArgs)
import Text.Read (readMaybe)
import Data.Maybe (mapMaybe)
import Data.List
import System.Console.Haskeline
import Control.Monad.IO.Class (liftIO)


-- Logo --------------------------------------------------------------------------------------------
logo :: String
logo = " ▄█████     █████▄      ▄█████\n\
       \ ▀▀▀▄▄▄     ██▄▄██      ██\n\
       \ █████▀     ██▄▄█▀      ▀█████\n\
       \ _______   _______   ____________\n\
       \| Stack |_| Based |_| Calculator |\n\
       \`-0---0-' `-0---0-' `--0------0--'"


-- Type definitions --------------------------------------------------------------------------------
data Number
    = IntNum Integer
    | DoubleNum Double
    deriving (Show, Eq)

type Stack = [Number]

type FuncEntry = (String, Stack -> Stack)

data SBCObj
    = Number Number
    | SBCFunc (Stack -> Stack)


-- Parser ------------------------------------------------------------------------------------------
type ProgramText = String
type Program     = [SBCObj]
type Token       = String


parseNumber :: Token -> Maybe Number
parseNumber tk =
    case (readMaybe tk, readMaybe tk) of
        (Just i, _) -> Just (IntNum i)
        (_, Just d) -> Just (DoubleNum d)
        (_, _)      -> Nothing


parseToken :: Token -> Maybe SBCObj
parseToken tk =
    case parseNumber tk of
        Just n  -> Just (Number n)
        Nothing -> case lookup tk funclist of
                       Just f -> Just (SBCFunc f)
                       Nothing -> Nothing


-- Functions ---------------------------------------------------------------------------------------
push :: Number -> Stack -> Stack
push n stack = n : stack


---- Arithmetic functions -----
toDouble :: Number -> Double
toDouble (IntNum n) = fromInteger n
toDouble (DoubleNum n) = n

sbcsum :: Stack -> Stack
sbcsum (IntNum x1 : IntNum x0 : xs) = IntNum (x0 + x1) : xs
sbcsum (x1 : x0 : xs) = DoubleNum (toDouble x0 + toDouble x1) : xs
sbcsum stack = stack

sbcsubtract :: Stack -> Stack
sbcsubtract (IntNum x1 : IntNum x0 : xs) = IntNum (x0 - x1) : xs
sbcsubtract (x1 : x0 : xs) = DoubleNum (toDouble x0 - toDouble x1) : xs
sbcsubtract stack = stack

sbcmultiply :: Stack -> Stack
sbcmultiply (IntNum x1 : IntNum x0 : xs) = IntNum (x0 * x1) : xs
sbcmultiply (x1 : x0 : xs) = DoubleNum (toDouble x0 * toDouble x1) : xs
sbcmultiply stack = stack

sbcdivide :: Stack -> Stack
sbcdivide (IntNum x1 : IntNum x0 : xs)
    | and [rem x0 x1 == 0, x1 /= 0] = IntNum (x0 `div` x1) : xs
    | otherwise = DoubleNum (fromInteger x0 / fromInteger x1) : xs
sbcdivide (x1:x0:xs) = DoubleNum (toDouble x0 / toDouble x1) : xs
sbcdivide stack = stack

sbcpow :: Stack -> Stack
sbcpow (IntNum x1 : IntNum x0 : xs)
    | x1 >= 0   = IntNum (x0^x1) : xs
    | otherwise = DoubleNum (fromInteger x0 ^^ x1) : xs
sbcpow (x1:x0:xs) = DoubleNum (toDouble x0 ** toDouble x1) : xs
sbcpow stack = stack


---- Stack operations ----
dup :: Stack -> Stack
dup [] = []
dup (x:xs) = x:x:xs

rm :: Stack -> Stack
rm [] = []
rm (_:xs) = xs

clear :: Stack -> Stack
clear _ = []

swap :: Stack -> Stack
swap (x1:x0:xs) = x0:x1:xs
swap stack = stack


---- Function list ----
funclist :: [FuncEntry]
funclist = [("+", sbcsum),
            ("-", sbcsubtract),
            ("*", sbcmultiply),
            ("/", sbcdivide),
            ("^", sbcpow),
            ("pi", push (DoubleNum (acos (-1)))),
            ("e", push (DoubleNum (exp 1))),
            ("dup", dup),
            ("rm", rm),
            ("clear", clear),
            ("swap", swap)]


-- Compiler ----------------------------------------------------------------------------------------
compile :: ProgramText -> Program
compile text = mapMaybe parseToken (words text)


-- -- Execution ---------------------------------------------------------------------------------------
execute :: Program -> Stack -> Stack
execute [] stack = stack
execute (Number n:xs) stack = execute xs (push n stack)
execute (SBCFunc f:xs) stack = execute xs (f stack)


-- REPL --------------------------------------------------------------------------------------------
pretty :: Number -> String
pretty (IntNum n) = show n
pretty (DoubleNum n) = show n


printStack :: Stack -> IO ()
printStack stack = putStr "["
                >> mapM_ putStr (intersperse " " (map pretty (reverse stack)))
                >> putStrLn "]"


clearScreen :: IO ()
clearScreen = putStr "\ESC[2J\ESC[H"


promptIcon :: String
-- promptIcon = "\xF51E " -- 
promptIcon = "sbc"


repl :: Stack -> InputT IO ()
repl stack = do
    liftIO clearScreen
    liftIO (putStrLn logo)
    outputStr "\n\n"
    liftIO (printStack stack)
    outputStr "\n"
    minput <- getInputLine (promptIcon ++ "> ")
    case minput of
        Nothing -> return ()
        Just line
            | line `elem` [":q", "exit"] -> return ()
            | otherwise -> repl (execute (compile line) stack)



-- Main --------------------------------------------------------------------------------------------
main :: IO ()
main = do
    args <- getArgs
    if  length args == 1 then do
        input <- readFile (args !! 0)
        printStack (execute (compile input) [])
    else if length args == 0 then do
        runInputT defaultSettings (repl [])
    else
        putStrLn "Usage: sbc [filename]"
