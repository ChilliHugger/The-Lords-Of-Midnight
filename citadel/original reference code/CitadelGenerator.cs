using System.Text;

namespace LomCode;

public class CitadelGenerator
{
    [Flags]
    private enum Direction
    {
        Up = 0x8,
        Right = 0x4,
        Down = 0x2,
        Left = 0x1,
        
        StartEnd = 0x10
    }
    
    private class Cell
    {
        public int Room;
        public Direction Exits;
    }

    private readonly Cell[] _buffer = new Cell[32 * 32];
    private Cell _dummyCell = new ();

    private int _xPos;
    private int _yPos;

    private int _xStop;
    private int _yStop;

    private int _boundsX1;
    private int _boundsX2;
    private int _boundsY1;
    private int _boundsY2;

    public void Generate()
    {
        for (var x = 0; x < _buffer.Length; x++)
        {
            _buffer[x] = new Cell();
        }
        
        _dummyCell = new Cell();
        
        _xPos = 2;
        _yPos = 2;
        _xStop = 2;
        _yStop = 12;
        _boundsX1 = 0;
        _boundsX2 = 5;
        _boundsY1 = 0;
        _boundsY2 = 15;
        
        PlotPath();
        
        _xPos = 2;
        _yPos = 2;
        _xStop = 7;
        _yStop = 2;
        _boundsX1 = 2;
        _boundsX2 = 8;
        _boundsY1 = 0;
        _boundsY2 = 5;
        
        PlotPath();

        for (var i1 = 0; i1 < 1; i1++)
        {
            for (var i2 = 0; i2 < 3; i2++)
            {
                _xStop += 5;
                _boundsX1 += 5;
                _boundsX2 += 5;
                
                PlotPath();
            }

            _yStop += 5;
            _boundsX1 += 3;
            _boundsX2 += 2;
            _boundsY1 += 2;
            _boundsY2 += 3;
            
            PlotPath();

            _yStop += 5;
            _boundsY1 += 5;
            _boundsY2 += 5;
            
            PlotPath();

            _boundsX1 += 2;
            _boundsX2 += 3;
            _boundsY1 += 3;
            _boundsY2 += 2;

            for (var i2 = 0; i2 < 4; i2++)
            {
                _xStop -= 5;
                _boundsX1 -= 5;
                _boundsX2 -= 5;
                
                PlotPath();
            }

            _yStop += 5;
            _boundsX1 -= 2;
            _boundsX2 -= 3;
            _boundsY1 += 2;
            _boundsY2 += 3;
            
            PlotPath();

            _yStop += 5;
            _boundsY1 += 5;
            _boundsY2 += 5;
            
            PlotPath();

            _xStop += 5;
            _boundsX1 += 2;
            _boundsX2 += 3;
            _boundsY1 += 3;
            _boundsY2 += 2;
            
            PlotPath();
        }

        for (var i1 = 0; i1 < 3; i1++)
        {
            _xStop += 5;
            _boundsX1 += 5;
            _boundsX2 += 5;
            
            PlotPath();
        }

        _boundsX1 = 0;
        _boundsX2 = 32;
        _boundsY1 = 0;
        _boundsY2 = 32;
        
        DumpBuffer();

        for (var i1 = 0; i1 < 300; i1++)
        {
            AddLeafRooms();
            DumpBuffer();
        }
    }

    private Cell GetBufferCell(int x, int y)
    {
        x = x & 0xFFFF;
        y = y & 0xFFFF;

        if (x >= _boundsX1 && x < _boundsX2 &&
            y >= _boundsY1 && y < _boundsY2)
        {
            return _buffer[y * 32 + x];
        }

        return _dummyCell;
    }

    private int GetRandom()
    {
        return Random.Shared.Next(65536);
    }

    private struct XY
    {
        public int X;
        public int Y;

        public XY(int x, int y)
        {
            X = x;
            Y = y;
        }
    }

    private readonly XY[] _offsets =
    [
        new XY(0, 1),
        new XY(1, 0),
        new XY(0, -1),
        new XY(-1, 0)
    ];

    private class OutIn
    {
        public Direction Out;
        public Direction In;
    }
    
    private readonly OutIn[] _directions =
    [
        new OutIn { Out = Direction.Up, In = Direction.Down },
        new OutIn { Out = Direction.Right, In = Direction.Left },
        new OutIn { Out = Direction.Down, In = Direction.Up },
        new OutIn { Out = Direction.Left, In = Direction.Right },
    ];

    private (Cell,int,int,int) GetNextFreeCell()
    {
        var rng = GetRandom();

        // Find _free_ in bounds cell
        
        for (var i = 0; i < 4; i++)
        {
            rng = ++rng & 0x3;

            var x = _xPos + _offsets[rng].X;
            var y = _yPos + _offsets[rng].Y;

            var cell = GetBufferCell(x, y);

            if (cell == _dummyCell)
            {
                continue;
            }

            if (cell.Exits == 0)
            {
                return (cell, x, y, rng);
            }
        }
        
        // No free cell. Just find in bounds

        int z = 0;
        do
        {
            rng = ++rng & 0x3;
            
            var x = _xPos + _offsets[rng].X;
            var y = _yPos + _offsets[rng].Y;

            var cell = GetBufferCell(x, y);

            if (cell != _dummyCell)
            {
                return (cell, x, y, rng);
            }
        } while (++z < 10);

        throw new Exception();
    }

    private void PlotPath()
    {
        var cell = GetBufferCell(_xPos, _yPos);
        cell.Exits |= Direction.StartEnd;
        
        var check = 0;
        
        do
        {
            do
            {
                var (nextCell, nextX, nextY, rng) = GetNextFreeCell();

                _xPos = nextX;
                _yPos = nextY;

                cell.Room = 0;
                cell.Exits |= _directions[rng].Out;

                nextCell.Room = 0;
                nextCell.Exits |= _directions[rng].In;

                if (++check == 250)
                {
                    
                }

                cell = nextCell;

            } while (_xPos != _xStop);
        } while (_yPos != _yStop);

        cell.Exits |= Direction.StartEnd;
    }

    private void DumpBuffer()
    {
        using var writer = new StreamWriter("dump.txt");
        
        for (var y = 0; y < 32; y++)
        {
            var sy = 31 - y;
            
            var sb = new StringBuilder();

            var symbols = "0123456789ABCDEF";
            
            // Ups
            for (var x = 0; x < 32; x++)
            {
                var index = (sy * 32) + x;
                var cell = _buffer[index];

                sb.Append(cell.Room == 0 ? ' ' : symbols[cell.Room - 1]);
                sb.Append(cell.Exits.HasFlag(Direction.Up) ? '|' : ' ');
                sb.Append(' ');
            }
            
            writer.WriteLine(sb.ToString());
            sb.Clear();
            
            // Left Rights
            for (var x = 0; x < 32; x++)
            {
                var index = (sy * 32) + x;
                var cell = _buffer[index];

                sb.Append(cell.Exits.HasFlag(Direction.Left) ? '-' : ' ');

                var isCurrent = (x == _xPos && sy == _yPos);
                var isStop = (x == _xStop && sy == _yStop);
                var withinX = (x >= _boundsX1) && (x < _boundsX2);
                var withinY = (sy >= _boundsY1) && (sy < _boundsY2);
                var isBoundary =
                    ((x == _boundsX1 || x == _boundsX2 - 1) && withinY) ||
                    ((sy == _boundsY1 || sy == _boundsY2 - 1) && withinX);
                
                sb.Append(
                    isCurrent ? '*' :
                    isStop ? 'E' :
                    cell.Exits.HasFlag(Direction.StartEnd) ? '@' :
                    isBoundary ? 'B' : '+');
                sb.Append(cell.Exits.HasFlag(Direction.Right) ? '-' : ' ');
            }
            
            writer.WriteLine(sb.ToString());
            sb.Clear();
            
            // Downs
            for (var x = 0; x < 32; x++)
            {
                var index = (sy * 32) + x;
                var cell = _buffer[index];

                sb.Append(' ');
                sb.Append(cell.Exits.HasFlag(Direction.Down) ? '|' : ' ');
                sb.Append(' ');
            }
            
            writer.WriteLine(sb.ToString());
        }
        
        writer.Flush();
    }

    private int _tempHigh;
    
    private void AddLeafRooms()
    {
        Cell cell;

        // Find non-blank cell
        
        do
        {
            _xPos =  GetRandom() & 0x1f;
            _yPos = GetRandom() & 0x1f;
            cell = GetBufferCell(_xPos, _yPos);
        } while (cell.Exits == 0);
        
        _tempHigh = cell.Room;

        if (cell.Room == 0)
        {
            var rnd = GetRandom() & 0xf;
            rnd++;
            _tempHigh = rnd;
        }
        
        // While the next cell is empty, move into it and bring decoration (High).

        while (true)
        {
            var (nextCell, nextX, nextY, rng) = GetNextFreeCell();
            _xPos = nextX;
            _yPos = nextY;

            if (nextCell.Exits != 0)
            {
                break;
            }

            cell.Exits |= _directions[rng].Out;
            cell = nextCell;
            cell.Room = _tempHigh;
            cell.Exits |= _directions[rng].In;
        }

        cell.Exits |= Direction.StartEnd;
    }
}