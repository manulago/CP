% Ring of processes: each knows the next PID (last points to first)
-module(ring).
-export([start/1, send/3, stop/1]).

start(N) when is_integer(N), N > 0 ->
    % spawn all processes with placeholder next
    Pids = [spawn_link(fun() -> loop(I, undefined) end) || I <- lists:seq(0, N-1)],
    % set next for each process (last -> first)
    lists:foreach(fun(I) ->
                          Pid = lists:nth(I+1, Pids),
                          Next = lists:nth(((I+1) rem N) + 1, Pids),
                          Pid ! {set_next, Next}
                  end, lists:seq(0, N-1)),
    hd(Pids).

send(Pid, Count, Msg) when is_integer(Count), Count >= 0 ->
    case Count of
        0 -> ok;
        _ -> Pid ! {ring_msg, Count - 1, Msg}, ok
    end.

stop(Pid) ->
    % propagate stop around ring once: include origin to avoid infinite loop
    Pid ! {ring_stop, Pid}, ok.

loop(Index, Next) ->
    receive
        {set_next, N} ->
            loop(Index, N);

        {ring_msg, Left, Msg} ->
            io:format("~p receiving message ~p with ~p left~n", [Index, Msg, Left]),
            case Left of
                L when L > 0 -> Next ! {ring_msg, L-1, Msg};
                _ -> ok
            end,
            loop(Index, Next);

        {ring_stop, Origin} ->
            % forward stop unless we're the origin again
            case Next of
                Origin -> exit(normal);
                _ -> Next ! {ring_stop, Origin}, exit(normal)
            end;

        _Other ->
            loop(Index, Next)
    end.